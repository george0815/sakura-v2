#include "CPU_6502.h"
#include <cstdint>
#include <ratio>

// This file contains all the operations such as LDA, INX, CLC, etc
// Each operation takes in an addr (usually recieved from the addr mode function
// of a given instruction) and executes the necessary assignments/clears/sets
// the necessary flags, etc

// I organized them alphabetically rather than by function, although within each
// alphabetical section they are actually organized by function lol

// A - C

void CPU_6502::ADC(uint16_t addr) {} // Add with carry

// Bitwise AND, also set flags
void CPU_6502::AND(uint16_t addr) {

  A &= READ(addr);
  if (A == 0x00) {
    SET_FLAG(STATUS_FLAG::ZERO);
  }
  if (A & 0x80) {
    SET_FLAG(STATUS_FLAG::NEG);
  }
}
void CPU_6502::ASL(uint16_t addr) {} // Arithmetic shift left

//==========================
// BRANCH OPERATIONS - basically just calls the branch helper function
//==========================

void CPU_6502::BCC(uint16_t addr) {
  BRANCH(addr, !STATUS_FLAG::CARRY);
} // Branch if carry clear
void CPU_6502::BCS(uint16_t addr) {
  BRANCH(addr, STATUS_FLAG::CARRY);
} // Branch if carry set
void CPU_6502::BEQ(uint16_t addr) {
  BRANCH(addr, STATUS_FLAG::ZERO);
} // Branch if equal
void CPU_6502::BMI(uint16_t addr) {
  BRANCH(addr, STATUS_FLAG::NEG);
} // Branch if minus
void CPU_6502::BNE(uint16_t addr) {
  BRANCH(addr, !STATUS_FLAG::ZERO);
} // Branch if not equal
void CPU_6502::BPL(uint16_t addr) {
  BRANCH(addr, !STATUS_FLAG::NEG);
} // Branch if plus
void CPU_6502::BVC(uint16_t addr) {
  BRANCH(addr, !STATUS_FLAG::OVERFLOW);
} // Branch if overflow clear
void CPU_6502::BVS(uint16_t addr) {
  BRANCH(addr, STATUS_FLAG::OVERFLOW);
} // Branch if overflow set

// Break (software IRQ), only way for the program to trigger an interrupt.
// Pushes program counter to stack, then sets interrupt disable and B flags to 1
// before also pushing the status register to stack. Finally the program counter
// is set to the IRQ vector.
void CPU_6502::BRK(uint16_t addr) {

  // Push hi byte first
  PUSH((PC & 0xFF00) >> 8);
  // Then lo byte
  PUSH(PC & 0x00FF);

  // Set flags
  SET_FLAG(STATUS_FLAG::INT_DISABLE);
  SET_FLAG(STATUS_FLAG::B_FLAG);

  // Push status and clear b flag
  PUSH(STATUS_REGISTER);
  CLEAR_FLAG(STATUS_FLAG::B_FLAG);

  // Set PC
  PC = IRQ_VECTOR;
}

// ANDs the accumulator with a memory value but does not affect any registers,
// just sets flags.
void CPU_6502::BIT(uint16_t addr) {

  uint8_t temp = A & READ(addr);
  if (temp == 0x00) {
    SET_FLAG(STATUS_FLAG::ZERO);
  }
  if (temp == 0x80) {
    SET_FLAG(STATUS_FLAG::NEG);
  }
  if (temp == 0x40) {
    SET_FLAG(STATUS_FLAG::OVERFLOW);
  }
}

//==========================
// CLEAR OPERATIONS - basically just calls the flag helper function
//==========================

// Clear carry
void CPU_6502::CLC(uint16_t addr) { CLEAR_FLAG(STATUS_FLAG::CARRY); }
// Clear decimal
void CPU_6502::CLD(uint16_t addr) { CLEAR_FLAG(STATUS_FLAG::DECIMAL); }
// Clear interrupt disable
void CPU_6502::CLI(uint16_t addr) { CLEAR_FLAG(STATUS_FLAG::INT_DISABLE); }
// Clear overflow
void CPU_6502::CLV(uint16_t addr) { CLEAR_FLAG(STATUS_FLAG::OVERFLOW); }

// Compare A register to a value in memory and set flags, no register values are
// changed
void CPU_6502::CMP(uint16_t addr) {

  uint8_t val = READ(addr);

  if (A >= val) {
    SET_FLAG(STATUS_FLAG::CARRY);
  }
  if (A == val) {
    SET_FLAG(STATUS_FLAG::ZERO);
  }
  if ((A - val) & 0x80) {
    SET_FLAG(STATUS_FLAG::NEG);
  }
}
// Compare X register to a value in memory
void CPU_6502::CPX(uint16_t addr) {

  uint8_t val = READ(addr);
  if (X >= val) {
    SET_FLAG(STATUS_FLAG::CARRY);
  }
  if (X == val) {
    SET_FLAG(STATUS_FLAG::ZERO);
  }
  if ((X - val) & 0x80) {
    SET_FLAG(STATUS_FLAG::NEG);
  }
}
// Compare Y register to a value in memory
void CPU_6502::CPY(uint16_t addr) {

  uint8_t val = READ(addr);

  if (Y >= val) {
    SET_FLAG(STATUS_FLAG::CARRY);
  }
  if (Y == val) {
    SET_FLAG(STATUS_FLAG::ZERO);
  }
  if ((Y - val) & 0x80) {
    SET_FLAG(STATUS_FLAG::NEG);
  }
}

//==========================
// DECREMENT OPERATIONS - increments registers/values in memory and sets flags
//==========================

// Decrement memory and set flags
void CPU_6502::DEC(uint16_t addr) {

  uint8_t value = (READ(addr) - 1) & 0x00FF;
  WRITE(addr, value);
  if (value == 0x00) {
    SET_FLAG(STATUS_FLAG::ZERO);
  }
  if (value & 0x80) {
    SET_FLAG(STATUS_FLAG::NEG);
  }
}
// Decrement X register and set flags
void CPU_6502::DEX(uint16_t addr) {

  X--;
  if (X == 0x00) {
    SET_FLAG(STATUS_FLAG::ZERO);
  }
  if (X & 0x80) {
    SET_FLAG(STATUS_FLAG::NEG);
  }
}
// Decrement Y register and set flags
void CPU_6502::DEY(uint16_t addr) {

  Y--;
  if (Y == 0x00) {
    SET_FLAG(STATUS_FLAG::ZERO);
  }
  if (Y & 0x80) {
    SET_FLAG(STATUS_FLAG::NEG);
  }
}

// Bitwise exclusive OR and set flags
void CPU_6502::EOR(uint16_t addr) {

  A ^= READ(addr);
  if (A == 0x00) {
    SET_FLAG(STATUS_FLAG::ZERO);
  }
  if (A & 0x80) {
    SET_FLAG(STATUS_FLAG::NEG);
  }
}

//==========================
// INCREMENT OPERATIONS - increments registers/values in memory and sets flags
//==========================

// Increment memory and set flags
void CPU_6502::INC(uint16_t addr) {
  uint8_t value = (READ(addr) + 1) & 0x00FF;
  WRITE(addr, value);
  if (value == 0x00) {
    SET_FLAG(STATUS_FLAG::ZERO);
  }
  if (value & 0x80) {
    SET_FLAG(STATUS_FLAG::NEG);
  }
}
// Increment X register and set flags
void CPU_6502::INX(uint16_t addr) {
  X++;
  if (X == 0x00) {
    SET_FLAG(STATUS_FLAG::ZERO);
  }
  if (X & 0x80) {
    SET_FLAG(STATUS_FLAG::NEG);
  }
}
// Increment Y register and set flags
void CPU_6502::INY(uint16_t addr) {
  Y++;
  if (Y == 0x00) {
    SET_FLAG(STATUS_FLAG::ZERO);
  }
  if (Y & 0x80) {
    SET_FLAG(STATUS_FLAG::NEG);
  }
}

//==========================
// JUMP OPERATIONS - basically just sets the PC to a different address in memory
//==========================
void CPU_6502::JMP(uint16_t addr) { PC = addr; } // Jump
// Jump to subroutine, push the PC to the stack then set the PC
void CPU_6502::JSR(uint16_t addr) {

  // Push hi byte first
  PUSH((PC & 0xFF00) >> 8);
  // then lo byte
  PUSH(PC & 0x00FF);

  PC = addr;
}

//==========================
// LOAD OPERATIONS - basically just loads registers with a value from memory
//==========================

// Loads memory value into the accumulator and sets flags
void CPU_6502::LDA(uint16_t addr) {

  A = READ(addr);
  if (A == 0x00) {
    SET_FLAG(STATUS_FLAG::ZERO);
  }
  if (A & 0x80) {
    SET_FLAG(STATUS_FLAG::NEG);
  }
}
// Loads memory value into the X register and sets flags
void CPU_6502::LDX(uint16_t addr) {

  X = READ(addr);
  if (X == 0x00) {
    SET_FLAG(STATUS_FLAG::ZERO);
  }
  if (X & 0x80) {
    SET_FLAG(STATUS_FLAG::NEG);
  }
}
// Loads memory value into the Y register and sets flags
void CPU_6502::LDY(uint16_t addr) {

  Y = READ(addr);
  if (Y == 0x00) {
    SET_FLAG(STATUS_FLAG::ZERO);
  }
  if (Y & 0x80) {
    SET_FLAG(STATUS_FLAG::NEG);
  }
}

void CPU_6502::LSR(uint16_t addr) {} // Logical shift right

// M - T

void CPU_6502::NOP(uint16_t addr) { return; } // No operation

// Bitwise OR and set flags
void CPU_6502::ORA(uint16_t addr) {

  A |= READ(addr);
  if (A == 0x00) {
    SET_FLAG(STATUS_FLAG::ZERO);
  }
  if (A & 0x80) {
    SET_FLAG(STATUS_FLAG::NEG);
  }
}

// Stack operations

// Push A to stack
void CPU_6502::PHA(uint16_t addr) { PUSH(A); }
// Sets B flag and pushes status to stack
void CPU_6502::PHP(uint16_t addr) {

  SET_FLAG(STATUS_FLAG::B_FLAG);
  PUSH(STATUS_REGISTER);
}
// Pull A from the stack and set flags
void CPU_6502::PLA(uint16_t addr) {

  A = PULL();
  if (A == 0x00) {
    SET_FLAG(STATUS_FLAG::ZERO);
  }
  if (A & 0x80) {
    SET_FLAG(STATUS_FLAG::NEG);
  }
}

// Pull processor status from stack
void CPU_6502::PLP(uint16_t addr) { STATUS_REGISTER = PULL(); }

// Q - Z

// Rotate
void CPU_6502::ROL(uint16_t addr) {} // Rotate left
void CPU_6502::ROR(uint16_t addr) {} // Rotate right

//==========================
// RETURN OPERATIONS - pull the PC from the stack
//==========================

// Return from interrupt, pulls the status register, then the PC (lo byte first)
// from the stack
void CPU_6502::RTI(uint16_t addr) {

  STATUS_REGISTER = PULL();
  uint8_t lo_byte = PULL();
  uint8_t hi_byte = PULL();
  PC = (hi_byte << 8) | lo_byte;
}

// Return from subroutine, pulls the program counter from the stack then
// increments the PC.
void CPU_6502::RTS(uint16_t addr) {

  uint8_t lo_byte = PULL();
  uint8_t hi_byte = PULL();
  PC = (hi_byte << 8) | lo_byte;
  PC++;
}

void CPU_6502::SBC(uint16_t addr) {} // Subtract with carry

//==========================
// SET OPERATIONS - basically just calls the flag helper function
//==========================

// Set carry
void CPU_6502::SEC(uint16_t addr) { SET_FLAG(STATUS_FLAG::CARRY); }
// Set decimal
void CPU_6502::SED(uint16_t addr) { SET_FLAG(STATUS_FLAG::DECIMAL); }
// Set interrupt disable
void CPU_6502::SEI(uint16_t addr) { SET_FLAG(STATUS_FLAG::INT_DISABLE); }

//==========================
// STORE OPERATIONS - basically just writes registers to locations in memory
//==========================

void CPU_6502::STA(uint16_t addr) {
  WRITE(addr, A);
} // Store accumulator to a location in memory
void CPU_6502::STX(uint16_t addr) {
  WRITE(addr, X);
} // Store X register to a location in memory
void CPU_6502::STY(uint16_t addr) {
  WRITE(addr, Y);
} // Store Y register to a location in memory

//==========================
// TRANSFER OPERATIONS - just copies values from registers to other registers
//==========================

// Transfer accumulator value to the X register and set flags
void CPU_6502::TAX(uint16_t addr) {
  X = A;
  if (X == 0x00) {
    SET_FLAG(STATUS_FLAG::ZERO);
  }
  if (X & 0x80) {
    SET_FLAG(STATUS_FLAG::NEG);
  }
}
// Transfer accumulator value to the Y register and set flags
void CPU_6502::TAY(uint16_t addr) {

  Y = A;
  if (Y == 0x00) {
    SET_FLAG(STATUS_FLAG::ZERO);
  }
  if (Y & 0x80) {
    SET_FLAG(STATUS_FLAG::NEG);
  }
}
// Transfer stack pointer value to the X register and set flags
void CPU_6502::TSX(uint16_t addr) {

  X = SP;
  if (X == 0x00) {
    SET_FLAG(STATUS_FLAG::ZERO);
  }
  if (X & 0x80) {
    SET_FLAG(STATUS_FLAG::NEG);
  }
}
// Transfer X register value to the accumulator and set flags
void CPU_6502::TXA(uint16_t addr) {

  A = X;
  if (A == 0x00) {
    SET_FLAG(STATUS_FLAG::ZERO);
  }
  if ((A & 0x80) != 0) {
    SET_FLAG(STATUS_FLAG::NEG);
  }
}

// Transfer X register value to the stack pointer
void CPU_6502::TXS(uint16_t addr) { SP = X; }

// Transfer Y register value to the accumulator and set flags
void CPU_6502::TYA(uint16_t addr) {

  A = Y;
  if (A == 0x00) {
    SET_FLAG(STATUS_FLAG::ZERO);
  }
  if (A & 0x80) {
    SET_FLAG(STATUS_FLAG::NEG);
  }
}
