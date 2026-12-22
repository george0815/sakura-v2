#include "CPU_6502.h"
#include "BUS/BUS.h"
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <inttypes.h>
#include <iostream>
#include <sstream>

// This class represents the MOS 6502 CPU. The overall structure is as follows.
// There is a lookup table implemented as a 256 entry array of INSTRUCTION
// structs, indexed by instruction opcode/byte.
//
// Each INSTRUCTION struct contains a pointer to an addressing mode fucntion and
// an operation fucntion, as well as the amount of cylces the operation is
// expected to take.
//
// The addressing mode function resolves the address the will be used by the
// operation, page crossing cycle penalties are also handled here as well (in
// addition to the branch helper fucntion). The operation fucntion then uses
// that adderess (or no address if its implied), and executes the operation.
//
// At the start of the clock function the opcode is read in using the program
// counter, then used to index into the lookup table and get the instruction.
// The remaining cycles for that instruction is set, then the previously
// mentioned addr mode and opeation functions are called. The remaining cycles
// for the currently running operation is decremented every clock, and a new
// instruction is read in when the previous one is finished (remaining cycles =
// 0).
//

// Classic fetch -> decode -> execute
void CPU_6502::CLOCK() {

  // If previous instruction finished
  if (REMAINING_CYCLES == 0) {

    CURRENT_CPU_STATE.OPERAND_BYTES.clear();

    // Fetch instruction using program counter the lookup opcode in the lookup
    // table
    CURRENT_CPU_STATE.PROGRAM_COUNTER = PC; // Set for logging
    CURRENT_OPERATION = READ(PC++);

    INSTRUCTION current_instruction = LOOKUP_TABLE[CURRENT_OPERATION];

    // Set remaining cycles for instruction, also increment total cycles
    CURRENT_CPU_STATE.TOTAL_CPU_CYCLES_BEFORE_OP = TOTAL_CPU_CYCLES;
    REMAINING_CYCLES = current_instruction.CYLCES;
    TOTAL_CPU_CYCLES += current_instruction.CYLCES;

    uint16_t addr = (this->*current_instruction.ADDR_MODE)();

    // Since penalties such as page crossing can occur, set cycles in cpu state
    // after calling addr mode function

    // For temp logging
    CURRENT_CPU_STATE.ADDR = addr;

    // Print CPU state before operation is executed
    PRINT_CPU_STATE();

    (this->*current_instruction.OPERATION)(addr);
  }

  REMAINING_CYCLES--;
}

// Constructor, just sets up lookup table
CPU_6502::CPU_6502() {

  // Get ready for logging
  LOG = ofstream("tmp.log");

  // lambda that just inserts an instruction at <opcode> index
  auto insert_inst = [this](uint8_t opcode, uint8_t cycles, string mnemonic,
                            uint16_t (CPU_6502::*addr_mode)(),
                            void (CPU_6502::*operation)(uint16_t addr)) {
    LOOKUP_TABLE[opcode] = INSTRUCTION{mnemonic, cycles, addr_mode, operation};
  };

  //==========================
  // SETUP LOOKUP TABLE
  //==========================

  // ADC
  insert_inst(0x69, 2, "ADC", &CPU_6502::IMMEDIATE, &CPU_6502::ADC);
  insert_inst(0x65, 3, "ADC", &CPU_6502::ZERO_PAGE, &CPU_6502::ADC);
  insert_inst(0x75, 4, "ADC", &CPU_6502::ZERO_PAGE_INDEXED_X, &CPU_6502::ADC);
  insert_inst(0x6D, 4, "ADC", &CPU_6502::ABSOLUTE, &CPU_6502::ADC);

  insert_inst(0x7D, 4, "ADC", &CPU_6502::ABSOLUTE_INDEXED_X, &CPU_6502::ADC);
  insert_inst(0x79, 4, "ADC", &CPU_6502::ABSOLUTE_INDEXED_Y, &CPU_6502::ADC);
  insert_inst(0x61, 6, "ADC", &CPU_6502::INDEXED_INDIRECT_X, &CPU_6502::ADC);
  insert_inst(0x71, 5, "ADC", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::ADC);

  // AND
  insert_inst(0x29, 2, "AND", &CPU_6502::IMMEDIATE, &CPU_6502::AND);
  insert_inst(0x25, 3, "AND", &CPU_6502::ZERO_PAGE, &CPU_6502::AND);
  insert_inst(0x35, 4, "AND", &CPU_6502::ZERO_PAGE_INDEXED_X, &CPU_6502::AND);
  insert_inst(0x2D, 4, "AND", &CPU_6502::ABSOLUTE, &CPU_6502::AND);

  insert_inst(0x3D, 4, "AND", &CPU_6502::ABSOLUTE_INDEXED_X, &CPU_6502::AND);
  insert_inst(0x39, 4, "AND", &CPU_6502::ABSOLUTE_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x21, 6, "AND", &CPU_6502::INDEXED_INDIRECT_X, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // ASL
  insert_inst(0x0A, 2, "ASL", &CPU_6502::ACCUMULATOR, &CPU_6502::ASL);
  insert_inst(0x06, 5, "ASL", &CPU_6502::ZERO_PAGE, &CPU_6502::ASL);
  insert_inst(0x16, 6, "ASL", &CPU_6502::ZERO_PAGE_INDEXED_X, &CPU_6502::ASL);
  insert_inst(0x0E, 6, "ASL", &CPU_6502::ABSOLUTE, &CPU_6502::ASL);
  insert_inst(0x1E, 7, "ASL", &CPU_6502::ABSOLUTE_INDEXED_X, &CPU_6502::ASL);

  // BCC
  insert_inst(0x90, 2, "BCC", &CPU_6502::RELATIVE, &CPU_6502::BCC);

  // BCS
  insert_inst(0xB0, 2, "BCS", &CPU_6502::RELATIVE, &CPU_6502::BCS);

  // BEQ
  insert_inst(0xF0, 2, "BEQ", &CPU_6502::RELATIVE, &CPU_6502::BEQ);

  // BIT
  insert_inst(0x2C, 4, "BIT", &CPU_6502::ABSOLUTE, &CPU_6502::BIT);
  insert_inst(0x24, 3, "BIT", &CPU_6502::ZERO_PAGE, &CPU_6502::BIT);

  // BMI
  insert_inst(0x30, 2, "BMI", &CPU_6502::RELATIVE, &CPU_6502::BMI);

  // BNE
  insert_inst(0xD0, 2, "BNE", &CPU_6502::RELATIVE, &CPU_6502::BNE);

  // BPL
  insert_inst(0x10, 2, "BPL", &CPU_6502::RELATIVE, &CPU_6502::BPL);

  // BRK
  insert_inst(0x00, 7, "BRK", &CPU_6502::IMPLIED, &CPU_6502::BRK);
  insert_inst(0x00, 7, "BRK", &CPU_6502::IMMEDIATE, &CPU_6502::BRK);

  // BVC
  insert_inst(0x50, 2, "BVC", &CPU_6502::RELATIVE, &CPU_6502::BVC);

  // BVS
  insert_inst(0x70, 2, "BVS", &CPU_6502::RELATIVE, &CPU_6502::BVS);

  // CLC
  insert_inst(0x18, 2, "CLC", &CPU_6502::IMPLIED, &CPU_6502::CLC);

  // CLD
  insert_inst(0xD8, 2, "CLD", &CPU_6502::IMPLIED, &CPU_6502::CLD);

  // CLI
  insert_inst(0x58, 2, "CLI", &CPU_6502::IMPLIED, &CPU_6502::CLI);

  // CLV
  insert_inst(0xB8, 2, "CLV", &CPU_6502::IMPLIED, &CPU_6502::CLV);

  // CMP
  insert_inst(0xC9, 2, "CMP", &CPU_6502::IMMEDIATE, &CPU_6502::CMP);
  insert_inst(0xC5, 3, "CMP", &CPU_6502::ZERO_PAGE, &CPU_6502::CMP);
  insert_inst(0xD5, 4, "CMP", &CPU_6502::ZERO_PAGE_INDEXED_X, &CPU_6502::CMP);
  insert_inst(0xCD, 4, "CMP", &CPU_6502::ABSOLUTE, &CPU_6502::CMP);
  insert_inst(0xDD, 4, "CMP", &CPU_6502::ABSOLUTE_INDEXED_X, &CPU_6502::CMP);
  insert_inst(0xD9, 4, "CMP", &CPU_6502::ABSOLUTE_INDEXED_Y, &CPU_6502::CMP);
  insert_inst(0xC1, 6, "CMP", &CPU_6502::INDEXED_INDIRECT_X, &CPU_6502::CMP);
  insert_inst(0xD1, 5, "CMP", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::CMP);

  // CPX
  insert_inst(0xE0, 2, "CPX", &CPU_6502::IMMEDIATE, &CPU_6502::CPX);
  insert_inst(0xE4, 3, "CPX", &CPU_6502::ZERO_PAGE, &CPU_6502::CPX);
  insert_inst(0xEC, 4, "CPX", &CPU_6502::ABSOLUTE, &CPU_6502::CPX);

  // CPY
  insert_inst(0xC0, 2, "CPY", &CPU_6502::IMMEDIATE, &CPU_6502::CPY);
  insert_inst(0xC4, 3, "CPY", &CPU_6502::ZERO_PAGE, &CPU_6502::CPY);
  insert_inst(0xCC, 4, "CPY", &CPU_6502::ABSOLUTE, &CPU_6502::CPY);

  // DEC
  insert_inst(0xC6, 5, "DEC", &CPU_6502::ZERO_PAGE, &CPU_6502::DEC);
  insert_inst(0xD6, 6, "DEC", &CPU_6502::ZERO_PAGE_INDEXED_X, &CPU_6502::DEC);
  insert_inst(0xCE, 6, "DEC", &CPU_6502::ABSOLUTE, &CPU_6502::DEC);
  insert_inst(0xDE, 7, "DEC", &CPU_6502::ABSOLUTE_INDEXED_X, &CPU_6502::DEC);

  // DEX
  insert_inst(0xCA, 2, "DEX", &CPU_6502::IMPLIED, &CPU_6502::DEX);

  // DEY
  insert_inst(0x88, 2, "DEY", &CPU_6502::IMPLIED, &CPU_6502::DEY);

  // EOR
  insert_inst(0x49, 2, "EOR", &CPU_6502::IMMEDIATE, &CPU_6502::EOR);
  insert_inst(0x45, 3, "EOR", &CPU_6502::ZERO_PAGE, &CPU_6502::EOR);
  insert_inst(0x55, 4, "EOR", &CPU_6502::ZERO_PAGE_INDEXED_X, &CPU_6502::EOR);
  insert_inst(0x4D, 4, "EOR", &CPU_6502::ABSOLUTE, &CPU_6502::EOR);
  insert_inst(0x5D, 4, "EOR", &CPU_6502::ABSOLUTE_INDEXED_X, &CPU_6502::EOR);
  insert_inst(0x59, 4, "EOR", &CPU_6502::ABSOLUTE_INDEXED_Y, &CPU_6502::EOR);
  insert_inst(0x41, 6, "EOR", &CPU_6502::INDEXED_INDIRECT_X, &CPU_6502::EOR);
  insert_inst(0x51, 5, "EOR", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::EOR);

  // INC
  insert_inst(0xE6, 5, "INC", &CPU_6502::ZERO_PAGE, &CPU_6502::INC);
  insert_inst(0xF6, 6, "INC", &CPU_6502::ZERO_PAGE_INDEXED_X, &CPU_6502::INC);
  insert_inst(0xEE, 6, "INC", &CPU_6502::ABSOLUTE, &CPU_6502::INC);
  insert_inst(0xFE, 7, "INC", &CPU_6502::ABSOLUTE_INDEXED_X, &CPU_6502::INC);

  // INX
  insert_inst(0xE8, 2, "INX", &CPU_6502::IMPLIED, &CPU_6502::INX);

  // INY
  insert_inst(0xC8, 2, "INY", &CPU_6502::IMPLIED, &CPU_6502::INY);

  // JMP
  insert_inst(0x4C, 3, "JMP", &CPU_6502::ABSOLUTE, &CPU_6502::JMP);
  insert_inst(0x6C, 5, "JMP", &CPU_6502::INDIRECT, &CPU_6502::JMP);

  // JSR
  insert_inst(0x20, 6, "JSR", &CPU_6502::ABSOLUTE, &CPU_6502::JSR);

  // LDA
  insert_inst(0xA9, 2, "LDA", &CPU_6502::IMMEDIATE, &CPU_6502::LDA);
  insert_inst(0xA5, 3, "LDA", &CPU_6502::ZERO_PAGE, &CPU_6502::LDA);
  insert_inst(0xB5, 4, "LDA", &CPU_6502::ZERO_PAGE_INDEXED_X, &CPU_6502::LDA);
  insert_inst(0xAD, 4, "LDA", &CPU_6502::ABSOLUTE, &CPU_6502::LDA);
  insert_inst(0xBD, 4, "LDA", &CPU_6502::ABSOLUTE_INDEXED_X, &CPU_6502::LDA);
  insert_inst(0xB9, 4, "LDA", &CPU_6502::ABSOLUTE_INDEXED_Y, &CPU_6502::LDA);
  insert_inst(0xA1, 6, "LDA", &CPU_6502::INDEXED_INDIRECT_X, &CPU_6502::LDA);
  insert_inst(0xB1, 5, "LDA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::LDA);

  // LDX
  insert_inst(0xA2, 2, "LDX", &CPU_6502::IMMEDIATE, &CPU_6502::LDX);
  insert_inst(0xA6, 3, "LDX", &CPU_6502::ZERO_PAGE, &CPU_6502::LDX);
  insert_inst(0xB6, 4, "LDX", &CPU_6502::ZERO_PAGE_INDEXED_Y, &CPU_6502::LDX);
  insert_inst(0xAE, 4, "LDX", &CPU_6502::ABSOLUTE, &CPU_6502::LDX);
  insert_inst(0xBE, 4, "LDX", &CPU_6502::ABSOLUTE_INDEXED_Y, &CPU_6502::LDX);

  // LDY
  insert_inst(0xA0, 2, "LDY", &CPU_6502::IMMEDIATE, &CPU_6502::LDY);
  insert_inst(0xA4, 3, "LDY", &CPU_6502::ZERO_PAGE, &CPU_6502::LDY);
  insert_inst(0xB4, 4, "LDY", &CPU_6502::ZERO_PAGE_INDEXED_X, &CPU_6502::LDY);
  insert_inst(0xAC, 4, "LDY", &CPU_6502::ABSOLUTE, &CPU_6502::LDY);
  insert_inst(0xBC, 4, "LDY", &CPU_6502::ABSOLUTE_INDEXED_X, &CPU_6502::LDY);

  // LSR
  insert_inst(0x4A, 2, "LSR", &CPU_6502::ACCUMULATOR, &CPU_6502::LSR);
  insert_inst(0x46, 5, "LSR", &CPU_6502::ZERO_PAGE, &CPU_6502::LSR);
  insert_inst(0x56, 6, "LSR", &CPU_6502::ZERO_PAGE_INDEXED_X, &CPU_6502::LSR);
  insert_inst(0x4E, 6, "LSR", &CPU_6502::ABSOLUTE, &CPU_6502::LSR);
  insert_inst(0x5E, 7, "LSR", &CPU_6502::ABSOLUTE_INDEXED_X, &CPU_6502::LSR);

  // NOP
  insert_inst(0xEA, 2, "NOP", &CPU_6502::IMPLIED, &CPU_6502::NOP);

  // ORA
  insert_inst(0x09, 2, "ORA", &CPU_6502::IMMEDIATE, &CPU_6502::ORA);
  insert_inst(0x05, 3, "ORA", &CPU_6502::ZERO_PAGE, &CPU_6502::ORA);
  insert_inst(0x15, 4, "ORA", &CPU_6502::ZERO_PAGE_INDEXED_X, &CPU_6502::ORA);
  insert_inst(0x0D, 4, "ORA", &CPU_6502::ABSOLUTE, &CPU_6502::ORA);
  insert_inst(0x1D, 4, "ORA", &CPU_6502::ABSOLUTE_INDEXED_X, &CPU_6502::ORA);
  insert_inst(0x19, 4, "ORA", &CPU_6502::ABSOLUTE_INDEXED_Y, &CPU_6502::ORA);
  insert_inst(0x01, 6, "ORA", &CPU_6502::INDEXED_INDIRECT_X, &CPU_6502::ORA);
  insert_inst(0x11, 5, "ORA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::ORA);

  // PHA
  insert_inst(0x48, 3, "PHA", &CPU_6502::IMPLIED, &CPU_6502::PHA);

  // PHP
  insert_inst(0x08, 3, "PHP", &CPU_6502::IMPLIED, &CPU_6502::PHP);

  // PLA
  insert_inst(0x68, 4, "PLA", &CPU_6502::IMPLIED, &CPU_6502::PLA);

  // PLP
  insert_inst(0x28, 4, "PLP", &CPU_6502::IMPLIED, &CPU_6502::PLP);

  // ROL
  insert_inst(0x2A, 2, "ROL", &CPU_6502::ACCUMULATOR, &CPU_6502::ROL);
  insert_inst(0x26, 5, "ROL", &CPU_6502::ZERO_PAGE, &CPU_6502::ROL);
  insert_inst(0x36, 6, "ROL", &CPU_6502::ZERO_PAGE_INDEXED_X, &CPU_6502::ROL);
  insert_inst(0x2E, 6, "ROL", &CPU_6502::ABSOLUTE, &CPU_6502::ROL);
  insert_inst(0x3E, 7, "ROL", &CPU_6502::ABSOLUTE_INDEXED_X, &CPU_6502::ROL);

  // ROR
  insert_inst(0x6A, 2, "ROR", &CPU_6502::ACCUMULATOR, &CPU_6502::ROR);
  insert_inst(0x66, 5, "ROR", &CPU_6502::ZERO_PAGE, &CPU_6502::ROR);
  insert_inst(0x76, 6, "ROR", &CPU_6502::ZERO_PAGE_INDEXED_X, &CPU_6502::ROR);
  insert_inst(0x6E, 6, "ROR", &CPU_6502::ABSOLUTE, &CPU_6502::ROR);
  insert_inst(0x7E, 7, "ROR", &CPU_6502::ABSOLUTE_INDEXED_X, &CPU_6502::ROR);

  // RTI
  insert_inst(0x40, 6, "RTI", &CPU_6502::IMPLIED, &CPU_6502::RTI);

  // RTS
  insert_inst(0x60, 6, "RTS", &CPU_6502::IMPLIED, &CPU_6502::RTS);

  // SBC
  insert_inst(0xE9, 2, "SBC", &CPU_6502::IMMEDIATE, &CPU_6502::SBC);
  insert_inst(0xE5, 3, "SBC", &CPU_6502::ZERO_PAGE, &CPU_6502::SBC);
  insert_inst(0xF5, 4, "SBC", &CPU_6502::ZERO_PAGE_INDEXED_X, &CPU_6502::SBC);
  insert_inst(0xED, 4, "SBC", &CPU_6502::ABSOLUTE, &CPU_6502::SBC);
  insert_inst(0xFD, 4, "SBC", &CPU_6502::ABSOLUTE_INDEXED_X, &CPU_6502::SBC);
  insert_inst(0xF9, 4, "SBC", &CPU_6502::ABSOLUTE_INDEXED_Y, &CPU_6502::SBC);
  insert_inst(0xE1, 6, "SBC", &CPU_6502::INDEXED_INDIRECT_X, &CPU_6502::SBC);
  insert_inst(0xF1, 5, "SBC", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::SBC);

  // SEC
  insert_inst(0x38, 2, "SEC", &CPU_6502::IMPLIED, &CPU_6502::SEC);

  // SED
  insert_inst(0xF8, 2, "SED", &CPU_6502::IMPLIED, &CPU_6502::SED);

  // SEI
  insert_inst(0x78, 2, "SEI", &CPU_6502::IMPLIED, &CPU_6502::SEI);

  // STA
  insert_inst(0x85, 3, "STA", &CPU_6502::ZERO_PAGE, &CPU_6502::STA);
  insert_inst(0x95, 4, "STA", &CPU_6502::ZERO_PAGE_INDEXED_X, &CPU_6502::STA);
  insert_inst(0x8D, 4, "STA", &CPU_6502::ABSOLUTE, &CPU_6502::STA);
  insert_inst(0x9D, 5, "STA", &CPU_6502::ABSOLUTE_INDEXED_X, &CPU_6502::STA);
  insert_inst(0x99, 5, "STA", &CPU_6502::ABSOLUTE_INDEXED_Y, &CPU_6502::STA);
  insert_inst(0x81, 6, "STA", &CPU_6502::INDEXED_INDIRECT_X, &CPU_6502::STA);
  insert_inst(0x91, 6, "STA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::STA);

  // STX
  insert_inst(0x86, 3, "STX", &CPU_6502::ZERO_PAGE, &CPU_6502::STX);
  insert_inst(0x96, 4, "STX", &CPU_6502::ZERO_PAGE_INDEXED_Y, &CPU_6502::STX);
  insert_inst(0x8E, 4, "STX", &CPU_6502::ABSOLUTE, &CPU_6502::STX);

  // STY
  insert_inst(0x84, 3, "STY", &CPU_6502::ZERO_PAGE, &CPU_6502::STY);
  insert_inst(0x94, 4, "STY", &CPU_6502::ZERO_PAGE_INDEXED_X, &CPU_6502::STY);
  insert_inst(0x8C, 4, "STY", &CPU_6502::ABSOLUTE, &CPU_6502::STY);

  // TAX
  insert_inst(0xAA, 2, "TAX", &CPU_6502::IMPLIED, &CPU_6502::TAX);

  // TAY
  insert_inst(0xA8, 2, "TAY", &CPU_6502::IMPLIED, &CPU_6502::TAY);

  // TSX
  insert_inst(0xBA, 2, "TSX", &CPU_6502::IMPLIED, &CPU_6502::TSX);

  // TXA
  insert_inst(0x8A, 2, "TXA", &CPU_6502::IMPLIED, &CPU_6502::TXA);

  // TXS
  insert_inst(0x9A, 2, "TXS", &CPU_6502::IMPLIED, &CPU_6502::TXS);

  // TYA
  insert_inst(0x98, 2, "TYA", &CPU_6502::IMPLIED, &CPU_6502::TYA);
}

/*---------------------------------
 * STACK HELPER FUNCTIONS
---------------------------------*/

// PULL helper function, decrements SP and returns the value at the top/bottom
// of the stack
uint8_t CPU_6502::PULL() {

  SP++; // Decrement SP (remember: descending stack so incrementing is
        // decrementing) to get the last pushed value
  uint16_t full_stack_addr =
      (0x01 << 8) |
      SP; // Construct full address, for example if the SP is FC: 0x01FC

  return READ(full_stack_addr);
}

// PUSH helper function, decrements SP and returns the value at the top/bottom
// of the stack
void CPU_6502::PUSH(uint8_t data) {

  uint16_t full_stack_addr =
      (0x01 << 8) |
      SP; // Construct full address, for example if the SP is FC: 0x01FC

  WRITE(full_stack_addr, data);

  SP--; // Increment SP (remember: descending stack so deccrementing is
        // incrementing)
}

/*---------------------------------
 * FLAG HELPER FUNCTIONS
---------------------------------*/

// Returns whether a flag in the status register (P) is set or clear
bool CPU_6502::GET_FLAG(int flag) { return (STATUS_REGISTER & flag); }

// Sets or clears flag in the status register. If true, ORs the status register
// with 1 left shifted by the bit of the flag to be set. For example, for
// setting interrupt disable (bit 2, or "the 3rd bit"), 1 << 2 is 0000 0100,
// 1111 1010 | 0000 0100 = 1111 1110.

// If false, ANDs the status register with the inverse
// of 1 left shifted by the bit of the flag to be set. For example, for clearing
// interrupt disable (bit 2, or "the 3rd bit"), 1 << 2 is 0000 0100, that
// inverted is 1111 1011, and 1111 1110 & 1111 1011 = 1111 1010
void CPU_6502::SET_FLAG(int flag, bool condition) {

  if (condition) {
    STATUS_REGISTER |= flag;
  } else {
    STATUS_REGISTER &= ~flag;
  }
}

/*---------------------------------
 * READ/WRITE
---------------------------------*/

// Calls BUS's read function
uint8_t CPU_6502::READ(uint16_t addr) { return NES_BUS->READ(addr); }
// Calls BUS's write function
void CPU_6502::WRITE(uint16_t addr, uint8_t data) {
  NES_BUS->WRITE(addr, data);
}

/*---------------------------------
 * MISC HELPER FUNCTIONS
---------------------------------*/

// Branch function, takes in an offset and a condition. Increments cycles once,
// checks condition and sets new PC if true. Increments cycles again if page is
// crossed. The offset/target_addr is calculated in the RELATIVE addr mode
// function. Condition is usually the return value of a GET_FLAG call.
void CPU_6502::BRANCH(uint16_t target_addr, bool condition) {

  if (condition) {

    // Cycle penalty for every branch taken
    TOTAL_CPU_CYCLES++;
    REMAINING_CYCLES++;

    // ANDing a value with 0xFF00
    //  checks if the high byte changed. For exmaple 00FF -> 0100 ; (OOFF &
    //  FF00)
    //  != (0100 & FF00), so a page was crossed.
    if ((PC & PAGE_MASK_FF00) !=
        (target_addr & PAGE_MASK_FF00)) { // Check for page crossing

      REMAINING_CYCLES++; // Another cycle penalty if page is crossed
      TOTAL_CPU_CYCLES++;
      PC = target_addr; // Set new PC, jumping to a different instruction within
                        // -128 ~ 127 bytes in memory.
    } else {
      PC = target_addr; // Set new PC, jumping to a different instruction within
                        // -128 ~ 127 bytes in memory.
    }
  }
}

// Connects CPU to the BUS.
void CPU_6502::CONNECT_BUS(BUS *bus) { NES_BUS = bus; }

/*---------------------------------
 * INTERRUPT HANDLING
---------------------------------*/

// Reset helper function. Sets all registers to 0 (except for the stack pointer,
// which gets set to 0xFF, an empty stack) and gets a new address by reading the
// values at the reset vector ($FFFC and $FFFD)
void CPU_6502::RESET() {

  // Set Pragram counter to addresses receieved from reset vector. On reset a
  // new address is formed from reading the value at $FFFC (lo byte) and the
  // value of the next address ($FFFD), the hi byte
  uint8_t new_pc_lo_byte = READ(RESET_VECTOR);
  uint8_t new_pc_hi_byte = READ((RESET_VECTOR + 1));

  // Set Pragram counter to addresses receieved from reset vector.
  PC = (new_pc_hi_byte << 8) | new_pc_lo_byte;

  // Reset registers
  A = 0x00;
  X = 0x00;
  Y = 0x00;
  SP = 0xFF;
  STATUS_REGISTER = 0x00 | 0x20; // Unused bit always pushed as 1

  // Set cycles
  REMAINING_CYCLES = 7;
  TOTAL_CPU_CYCLES += 7;
}

// Non-maskable interrupt handler. First the current program counter is pushed
// to the stack so that RTI can retrieve it later and resume. Then the proper
// flags are set (B flag is pushed as 0 so that the IRQ handler can distinguish
// between a BRK instruction and a normal IRQ, since B flag is pushed as 1 in a
// BRK instruction.)
void CPU_6502::NMI() {

  // Push program counter to stack, 16 bits so 2 pushes
  // hi byte first
  PUSH((PC >> 8) | 0x00FF);
  // then lo byte
  PUSH(PC | 0x00FF);

  // Set flags and push status register
  SET_FLAG(STATUS_FLAG::B_FLAG, false);
  SET_FLAG(STATUS_FLAG::INT_DISABLE, true);
  PUSH(STATUS_REGISTER);

  // Set cycles
  REMAINING_CYCLES = 7;
  TOTAL_CPU_CYCLES += 7;

  // Set Pragram counter to addresses receieved from reset vector. On reset a
  // new address is formed from reading the value at $FFFC (lo byte) and the
  // value of the next address ($FFFD), the hi byte
  uint8_t new_pc_lo_byte = READ(NMI_VECTOR);
  uint8_t new_pc_hi_byte = READ((NMI_VECTOR + 1));

  // Set Pragram counter to addresses receieved from reset vector.
  PC = (new_pc_hi_byte << 8) | new_pc_lo_byte;
}

// Normal interrupt request handler. Acts almost exactly the same as the NMI
// handler except:
// 1. Checks interrupt disable flag, and 2. Different vector
void CPU_6502::IRQ() {

  if (!GET_FLAG(STATUS_FLAG::INT_DISABLE)) {
    // Push program counter to stack, 16 bits so 2 pushes
    // hi byte first
    PUSH((PC >> 8) | 0x00FF);
    // then lo byte
    PUSH(PC | 0x00FF);

    // Set flags and push status register
    SET_FLAG(STATUS_FLAG::B_FLAG, false);
    SET_FLAG(STATUS_FLAG::INT_DISABLE, true);
    PUSH(STATUS_REGISTER);

    // Set cycles
    REMAINING_CYCLES = 7;
    TOTAL_CPU_CYCLES += 7;

    // Set Pragram counter to addresses receieved from reset vector. On reset a
    // new address is formed from reading the value at $FFFC (lo byte) and the
    // value of the next address ($FFFD), the hi byte
    uint8_t new_pc_lo_byte = READ(NMI_VECTOR);
    uint8_t new_pc_hi_byte = READ((NMI_VECTOR + 1));

    // Set Pragram counter to addresses receieved from reset vector.
    PC = (new_pc_hi_byte << 8) | new_pc_lo_byte;
  }
}

// Prints CPU state to stdout
void CPU_6502::PRINT_CPU_STATE() {

  // Print PC and current operation opcode byte
  LOG << format("{:X} {:X}", CURRENT_CPU_STATE.PROGRAM_COUNTER,
                CURRENT_OPERATION);

  // Print all operand bytes if any
  stringstream operand_bytes;
  for (uint8_t byte : CURRENT_CPU_STATE.OPERAND_BYTES) {
    operand_bytes << " " << uppercase << hex << static_cast<int>(byte);
  }

  // Convert string of bytes to cstring
  string bytes_str = operand_bytes.str();
  LOG << format("{:8}", bytes_str);

  // Print mnemonic TODO: Make this use printf later
  string mnemonic_str = LOOKUP_TABLE[CURRENT_OPERATION].MNEMONIC;
  const char *mnemonic_cstr = mnemonic_str.c_str();

  // Print used address and register state (NOTE: PRUu64 is a macro for an
  // unsigned 64 bit integer for portabliity)
  LOG << format(" {:3} {:6X} A:{:2X} X:{:2X} Y:{:2X} P:{:2X} SP:{:2X} CYC:{:d}"
                " \n",
                mnemonic_cstr, CURRENT_CPU_STATE.ADDR, A, X, Y, STATUS_REGISTER,
                SP, CURRENT_CPU_STATE.TOTAL_CPU_CYCLES_BEFORE_OP);
}
