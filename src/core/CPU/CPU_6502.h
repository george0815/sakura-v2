
#pragma once

#include <array>
#include <cstdint>
#include <fstream>
#include <string>
#include <vector>

// Main class representing the MOS 6502 CPU. For this emulator I went with a
// lookup table appraach with the opcodes as oppossed to the mega-switch
// statement appraach that is sometimes seen.
//
// Helper functions for gettings and settings flags, as well as branching are
// also included. Now, you may see that I never use private values. This is by
// design. This is not production code and creating getters and setters is extra
// work. An emulator is already pretty complicated to write so I wanted to make
// things as simple as possible.

using namespace std; // string

class BUS;

class CPU_6502 {

public:
  // Constructor
  CPU_6502();

  // Clock function, heart of the CPU.
  void CLOCK();

  /*-------------------------
   * HARDWARE
   ------------------------*/

  BUS *NES_BUS;
  void CONNECT_BUS(BUS *bus);

  /*-------------------------
   * REGISTERS
   ------------------------*/

  uint8_t A = 0x00;  // Accumulator
  uint8_t X = 0x00;  // Y Register
  uint8_t Y = 0x00;  // X Register
  uint8_t SP = 0xFF; // Stack Pointer, indexes into the stack at $0100 - $01FF
                     // (256 bytes) The NES uses a descending stack, which means
                     // that a value of FF for the stack pointer means that its
                     // empty, and that pushing something to the stack will
                     // decrease the SP to FE. Typically starts at 1FF
  uint8_t STATUS_REGISTER = 0 | 0x20; // Status Register (5th/6th is unused and
                                      // always pushed as 1, so | 0x20)
  uint16_t PC = 0;                    // 2 byte program counter

  enum STATUS_FLAG {

    CARRY = 1 << 0,
    ZERO = 1 << 1,
    INT_DISABLE = 1 << 2,
    DECIMAL = 1 << 3,
    B_FLAG = 1 << 4,
    // The 6th (or I guess 5th) bit has no effect, always pushed as 1, leaving
    // it out in this implementation
    OVERFLOW = 1 << 6,
    NEG = 1 << 7
  };

  /*-------------------------
   * INTERRUPT HANDLING
   ------------------------*/

  // The vectors are basically the location that the CPU_6502 jumps to when a
  // given interrupt occurs. For example in the case of a IRQ it will generally
  // read a new PC from FFFE - FFFF, the execute from there.

  const uint16_t RESET_VECTOR = 0xFFFC;
  const uint16_t IRQ_VECTOR = 0xFFFE;
  const uint16_t NMI_VECTOR = 0xFFFA;

  void NMI();   // Non-maskable interrupt
  void IRQ();   // interrupt request
  void RESET(); // Reset

  /*-------------------------
   * HELPER FUNCTIONS/VARIABLES
   ------------------------*/

  // Branch helper function, takes in an offset and a condition. Sets PC if
  // condition is true.
  void BRANCH(uint16_t target_addr, bool condition);

  // Returns whether a given flag in the status register is set
  bool GET_FLAG(int flag);

  // Sets or clears a given flag in the status register
  void SET_FLAG(int flag, bool condition);

  // Pulls value from the top (or I guess bottom in the NES's case...) of the
  // stack.
  uint8_t PULL();

  // Pushes value to the top (or I guess bottom in the NES's case...) of the
  // stack.
  void PUSH(uint8_t data);

  // Instruction struct, lookup table is an array where the index is the opcodde
  // (for ex $A9 for LDA with immediate addressing)
  struct INSTRUCTION {

    string MNEMONIC;
    bool PAGE_CROSS_PENALTY;
    uint8_t CYLCES; // cycles that the instruction will take to complete
    uint16_t (
        CPU_6502::*ADDR_MODE)(); // addressing mode, pointer to a function that
                                 // takes in no params and returns uint16_t
    void (CPU_6502::*OPERATION)(
        uint16_t addr); // Operation, pointer to function taking uint16_t
  };

  // struct that hold the CPU state, as an instruction is executing the
  // variables in the struct get assigned, and finally the whole things gets
  // printed out at the end of the instruction. NOTE: Used strictly for logging,
  // not for savestates.
  struct CPU_STATE {

    vector<uint8_t> OPERAND_BYTES;
    uint64_t TOTAL_CPU_CYCLES_BEFORE_OP;
    uint16_t PROGRAM_COUNTER;
    uint8_t A;
    uint8_t X;
    uint8_t Y;
    uint8_t P;
    uint8_t SP;
    uint16_t ADDR;
  };
  // Holds current state cycles, PC, and address being used by the CPU
  CPU_STATE CURRENT_CPU_STATE;

  // Log file
  ofstream LOG;

  // Prints CPU state to stdout
  void PRINT_CPU_STATE();

  // Holds the current opeation being executed
  uint8_t CURRENT_OPERATION;

  // Lookup table, vector of INSTRUCTION
  array<INSTRUCTION, 256> LOOKUP_TABLE;

  // Totol CPU cycles, mainly for logging/debugging purposes
  uint64_t TOTAL_CPU_CYCLES = 0;
  // Amount of cycles remaining for the instruction currently being executed
  uint64_t REMAINING_CYCLES = 0;

  // Bitmask used for checking if a page is crossed. ANDing a value with it
  // checks if the high byte changed. For exmaple 00FF -> 0100 ; (OOFF & FF00)
  // != (0100 & FF00), so a page was crossed.
  const uint16_t PAGE_MASK_FF00 = 0xFF00;

  /*-------------------------
   * READ/WRITE
   ------------------------*/

  uint8_t READ(uint16_t addr);
  void WRITE(uint16_t addr, uint8_t data);

  /*-------------------------
   * ADDRESSING MODES
   ------------------------*/

  // INDEXED

  uint16_t ZERO_PAGE_INDEXED_X();

  uint16_t ZERO_PAGE_INDEXED_Y();

  uint16_t ABSOLUTE_INDEXED_X();

  uint16_t ABSOLUTE_INDEXED_Y();

  uint16_t INDEXED_INDIRECT_X();

  uint16_t INDIRECT_INDEXED_Y();

  // NON-INDEXED

  uint16_t IMPLIED();

  uint16_t ACCUMULATOR();

  uint16_t IMMEDIATE();

  uint16_t ZERO_PAGE();

  uint16_t ABSOLUTE();

  uint16_t RELATIVE();

  uint16_t INDIRECT();

  /*-------------------------
   * OPCODES
   ------------------------*/

  // Opcodes are declared alphabetically rather than by the type of operation.
  // Easier for me to navigate that way. Although within each alphabetical
  // section they are grouped by fucntion.

  // A - C

  void ADC(uint16_t addr); // Add with carry
  void AND(uint16_t addr); // Bitwise AND
  void ASL(uint16_t addr); // Arithmetic shift left

  // Branching
  void BCC(uint16_t addr); // Branch if carry clear
  void BCS(uint16_t addr); // Branch if carry set
  void BEQ(uint16_t addr); // Branch if equal
  void BMI(uint16_t addr); // Branch if minus
  void BNE(uint16_t addr); // Branch if not equal
  void BPL(uint16_t addr); // Branch if plus
  void BVC(uint16_t addr); // Branch if overflow clear
  void BVS(uint16_t addr); // Branch if overflow set

  void BRK(uint16_t addr); // Break (software IRQ)

  void BIT(uint16_t addr); // Bit test

  // Clear
  void CLC(uint16_t addr); // Clear carry
  void CLD(uint16_t addr); // Clear decimal
  void CLI(uint16_t addr); // Clear interrupt disable
  void CLV(uint16_t addr); // Clear overflow

  // Compare
  void CMP(uint16_t addr); // Compare A
  void CPX(uint16_t addr); // Compare X
  void CPY(uint16_t addr); // Compare Y

  // D - L

  // Decrement
  void DEC(uint16_t addr); // Decrement memory
  void DEX(uint16_t addr); // Decrement X
  void DEY(uint16_t addr); // Decrement Y

  void EOR(uint16_t addr); // Bitware exclusive OR

  // Increment
  void INC(uint16_t addr); // Increment memory
  void INX(uint16_t addr); // Increment X
  void INY(uint16_t addr); // Increment Y

  // Jumping
  void JMP(uint16_t addr); // Jump
  void JSR(uint16_t addr); // Jump to subroutine

  // Loading
  void LDA(uint16_t addr); // Loads memory value into the accumulator
  void LDX(uint16_t addr); // Loads memory value into the X register
  void LDY(uint16_t addr); // Loads memory value into the Y register

  void LSR(uint16_t addr); // Logical shift right

  // M - T

  void NOP(uint16_t addr); // No operation

  void ORA(uint16_t addr); // Bitwise OR

  // Stack operations
  void PHA(uint16_t addr); // Push A to stack
  void PHP(uint16_t addr); // Push processor status to stack
  void PLA(uint16_t addr); // Pull A from stack
  void PLP(uint16_t addr); // Pull processor status from stack

  // Q - Z

  // Rotate
  void ROL(uint16_t addr); // Rotate left
  void ROR(uint16_t addr); // Rotate right

  // Return
  void RTI(uint16_t addr); // Return from interrupt
  void RTS(uint16_t addr); // Return from subroutine

  void SBC(uint16_t addr); // Subtract with carry

  // Set
  void SEC(uint16_t addr); // Set carry
  void SED(uint16_t addr); // Set decimal
  void SEI(uint16_t addr); // Set interrupt disable

  // Store
  void STA(uint16_t addr); // Store accumulator to a location in memory
  void STX(uint16_t addr); // Store X register to a location in memory
  void STY(uint16_t addr); // Store Y register to a location in memory

  // Transfer
  void TAX(uint16_t addr); // Transfer accumulator value to the X register
  void TAY(uint16_t addr); // Transfer accumulator value to the Y register
  void TSX(uint16_t addr); // Transfer stack pointer value to the X register
  void TXA(uint16_t addr); // Transfer X register value to the accumulator
  void TXS(uint16_t addr); // Transfer X register value to the stack pointer
  void TYA(uint16_t addr); // Transfer Y register value to the accumulator
};
