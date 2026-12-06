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
  insert_inst(0x24, 3, "BIT", &CPU_6502::ABSOLUTE, &CPU_6502::BIT);
  insert_inst(0x2C, 4, "BIT", &CPU_6502::ZERO_PAGE, &CPU_6502::BIT);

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
  insert_inst(0xC9, 2, "CMP", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::CMP);
  insert_inst(0xC5, 3, "CMP", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::CMP);
  insert_inst(0xD5, 4, "CMP", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::CMP);
  insert_inst(0xCD, 4, "CMP", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::CMP);
  insert_inst(0xDD, 4, "CMP", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::CMP);
  insert_inst(0xD9, 4, "CMP", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::CMP);
  insert_inst(0xC1, 6, "CMP", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::CMP);
  insert_inst(0xD1, 5, "CMP", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::CMP);

  // CPX
  insert_inst(0xE0, 2, "CPX", &CPU_6502::IMMEDIATE, &CPU_6502::CPX);
  insert_inst(0xE4, 3, "CPX", &CPU_6502::ZERO_PAGE, &CPU_6502::CPX);
  insert_inst(0xEC, 4, "CPX", &CPU_6502::ABSOLUTE, &CPU_6502::CPX);

  // CPY
  insert_inst(0xC0, 2, "CPY", &CPU_6502::IMMEDIATE, &CPU_6502::CPY);
  insert_inst(0xC4, 3, "CPY", &CPU_6502::ZERO_PAGE, &CPU_6502::CPY);
  insert_inst(0xCC, 4, "CPY", &CPU_6502::ABSOLUTE, &CPU_6502::CPY);

  // --- PAST HERE NOT DONE YET ---

  // DEC
  insert_inst(0x31, 5, "DEC", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::DEC);
  insert_inst(0x31, 6, "DEC", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::DEC);
  insert_inst(0x31, 6, "DEC", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::DEC);
  insert_inst(0x31, 7, "DEC", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::DEC);

  // DEX
  insert_inst(0x31, 2, "DEX", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::DEX);

  // DEY
  insert_inst(0x31, 2, "DEY", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::DEY);

  // EOR
  insert_inst(0x31, 2, "EOR", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::EOR);
  insert_inst(0x31, 3, "EOR", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::EOR);
  insert_inst(0x31, 4, "EOR", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::EOR);
  insert_inst(0x31, 4, "EOR", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::EOR);
  insert_inst(0x31, 4, "EOR", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::EOR);
  insert_inst(0x31, 4, "EOR", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::EOR);
  insert_inst(0x31, 6, "EOR", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::EOR);
  insert_inst(0x31, 5, "EOR", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::EOR);

  // INC
  insert_inst(0x31, 5, "INC", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::INC);
  insert_inst(0x31, 6, "INC", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::INC);
  insert_inst(0x31, 6, "INC", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::INC);
  insert_inst(0x31, 7, "INC", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::INC);

  // INX
  insert_inst(0x31, 2, "INX", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::INX);

  // INY
  insert_inst(0x31, 2, "INY", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::INY);

  // JMP
  insert_inst(0x31, 3, "JMP", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::JMP);
  insert_inst(0x31, 5, "JMP", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::JMP);

  // JSR
  insert_inst(0x31, 6, "JSR", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::JSR);

  // LDA
  insert_inst(0x31, 2, "LDA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::LDA);
  insert_inst(0x31, 3, "LDA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::LDA);
  insert_inst(0x31, 4, "LDA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::LDA);
  insert_inst(0x31, 4, "LDA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::LDA);
  insert_inst(0x31, 4, "LDA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::LDA);
  insert_inst(0x31, 4, "LDA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::LDA);
  insert_inst(0x31, 6, "LDA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::LDA);
  insert_inst(0x31, 5, "LDA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::LDA);

  // LDX
  insert_inst(0x31, 2, "LDX", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::LDX);
  insert_inst(0x31, 3, "LDX", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::LDX);
  insert_inst(0x31, 4, "LDX", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::LDX);
  insert_inst(0x31, 4, "LDX", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::LDX);
  insert_inst(0x31, 4, "LDX", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::LDX);

  // LDY
  insert_inst(0x31, 2, "LDY", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::LDY);
  insert_inst(0x31, 3, "LDY", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::LDY);
  insert_inst(0x31, 4, "LDY", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::LDY);
  insert_inst(0x31, 4, "LDY", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::LDY);
  insert_inst(0x31, 4, "LDY", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::LDY);

  // LSR
  insert_inst(0x31, 2, "LSR", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::LSR);
  insert_inst(0x31, 5, "LSR", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::LSR);
  insert_inst(0x31, 6, "LSR", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::LSR);
  insert_inst(0x31, 6, "LSR", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::LSR);
  insert_inst(0x31, 7, "LSR", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::LSR);

  // NOP
  insert_inst(0x31, 2, "NOP", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::NOP);

  // ORA
  insert_inst(0x31, 2, "ORA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::ORA);
  insert_inst(0x31, 3, "ORA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::ORA);
  insert_inst(0x31, 4, "ORA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::ORA);
  insert_inst(0x31, 4, "ORA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::ORA);
  insert_inst(0x31, 4, "ORA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::ORA);
  insert_inst(0x31, 4, "ORA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::ORA);
  insert_inst(0x31, 6, "ORA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::ORA);
  insert_inst(0x31, 5, "ORA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::ORA);

  // PHA
  insert_inst(0x31, 3, "PHA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::PHA);

  // PHP
  insert_inst(0x31, 3, "PHP", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::PHP);

  // PLA
  insert_inst(0x31, 4, "PLA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::PLA);

  // PLP
  insert_inst(0x31, 4, "PLP", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::PLP);

  // ROL
  insert_inst(0x31, 2, "ROL", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::ROL);
  insert_inst(0x31, 5, "ROL", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::ROL);
  insert_inst(0x31, 6, "ROL", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::ROL);
  insert_inst(0x31, 6, "ROL", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::ROL);
  insert_inst(0x31, 7, "ROL", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::ROL);

  // ROR
  insert_inst(0x31, 2, "ROR", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::ROR);
  insert_inst(0x31, 5, "ROR", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::ROR);
  insert_inst(0x31, 6, "ROR", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::ROR);
  insert_inst(0x31, 6, "ROR", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::ROR);
  insert_inst(0x31, 7, "ROR", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::ROR);

  // RTI
  insert_inst(0x31, 6, "RTI", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::RTI);

  // RTS
  insert_inst(0x31, 6, "RTS", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::RTS);

  // SBC
  insert_inst(0x31, 2, "SBC", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::SBC);
  insert_inst(0x31, 3, "SBC", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::SBC);
  insert_inst(0x31, 4, "SBC", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::SBC);
  insert_inst(0x31, 4, "SBC", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::SBC);
  insert_inst(0x31, 4, "SBC", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::SBC);
  insert_inst(0x31, 4, "SBC", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::SBC);
  insert_inst(0x31, 6, "SBC", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::SBC);
  insert_inst(0x31, 5, "SBC", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::SBC);

  // SEC
  insert_inst(0x31, 2, "SEC", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::SEC);

  // SED
  insert_inst(0x31, 2, "SED", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::SED);

  // SEI
  insert_inst(0x31, 2, "SEI", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::SEI);

  // STA
  insert_inst(0x31, 3, "STA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::STA);
  insert_inst(0x31, 4, "STA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::STA);
  insert_inst(0x31, 4, "STA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::STA);
  insert_inst(0x31, 5, "STA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::STA);
  insert_inst(0x31, 5, "STA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::STA);
  insert_inst(0x31, 6, "STA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::STA);
  insert_inst(0x31, 6, "STA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::STA);

  // STX
  insert_inst(0x31, 3, "STX", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::STX);
  insert_inst(0x31, 4, "STX", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::STX);
  insert_inst(0x31, 4, "STX", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::STX);

  // STY
  insert_inst(0x31, 3, "STY", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::STY);
  insert_inst(0x31, 4, "STY", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::STY);
  insert_inst(0x31, 4, "STY", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::STY);

  // TAX
  insert_inst(0x31, 2, "TAX", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::TAX);

  // TAY
  insert_inst(0x31, 2, "TAY", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::TAY);

  // TSX
  insert_inst(0x31, 2, "TSX", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::TSX);

  // TXA
  insert_inst(0x31, 2, "TXA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::TXA);

  // TXS
  insert_inst(0x31, 2, "TXS", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::TXS);

  // TYA
  insert_inst(0x31, 2, "TYA", &CPU_6502::INDIRECT_INDEXED_Y, &CPU_6502::TYA);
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
