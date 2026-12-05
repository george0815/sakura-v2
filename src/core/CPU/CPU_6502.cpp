#include "CPU_6502.h"
#include "BUS/BUS.h"
#include <cstdint>

void CPU_6502::NMI() { int test = 1 + 1; }

// Constructor, just sets up lookup table
CPU_6502::CPU_6502() {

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

  // --- PAST HERE NOT DONE YET ---

  // ASL
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // BCC
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // BCS
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // BEQ
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // BIT
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // BMI
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // BNE
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // BPL
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // BRK
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // BVC
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // BVS
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // CLC
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // CLD
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // CLI
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // CLV
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // CMP
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // CPX
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // CPY
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // DEC
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // DEX
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // DEY
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // EOR
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // INC
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // INX
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // INY
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // JMP
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // JSR
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // LDA
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // LDX
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // LDY
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // LSR
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // NOP
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // ORA
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // PHA
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // PHP
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // PLA
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // PLP
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // ROL
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // ROR
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // RTI
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // RTS
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // SBC
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // SEC
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // SED
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // SEI
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // STA
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // STX
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // STY
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // TAX
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // TAY
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // TSX
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // TXA
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // TXS
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);

  // TYA
  insert_inst(0x31, 5, "AND", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::AND);
}

// Returns whether a flag in the status register (P) is set or clear
bool CPU_6502::GET_FLAG(int flag) { return (STATUS_REGISTER & (1 << flag)); }

// Sets flag in the status register, ORs the status register with 1 left shifted
// by the bit of the flag to be set. For example, for setting interrupt disable
// (bit 2, or "the 3rd bit"), 1 << 2 is 0000 0100, 1111 1010 | 0000 0100 = 1111
// 1110
void CPU_6502::SET_FLAG(int flag) { (STATUS_REGISTER |= (1 << flag)); }

// Clears flag in the status register, ANDs the status register with the inverse
// of 1 left shifted by the bit of the flag to be set. For example, for clearing
// interrupt disable (bit 2, or "the 3rd bit"), 1 << 2 is 0000 0100, that
// inverted is 1111 1011, and 1111 1110 & 1111 1011 = 1111 1010
void CPU_6502::CLEAR_FLAG(int flag) { (STATUS_REGISTER &= ~(1 << flag)); }

// Calls BUS's read function
uint8_t CPU_6502::READ(uint16_t addr) { return NES_BUS->READ(addr); }
/* Calls BUS's write function
void CPU_6502::WRITE(uint16_t addr, uint8_t data) {
  NES_BUS->WRITE(addr, data);
}*/

void CPU_6502::CONNECT_BUS(BUS *bus) { NES_BUS = bus; }
