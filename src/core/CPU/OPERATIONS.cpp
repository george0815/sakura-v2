#include "CPU_6502.h"
#include <cstdint>
#include <iostream>

// This file contains all the operations such as LDA, INX, CLC, etc
// Each operation takes in an addr (usually recieved from the addr mode function
// of a given instruction) and executes the necessary assignments/clears/sets
// the necessary flags, etc

// I organized them alphabetically rather than by function, although within each
// alphabetical section they are actually organized by function lol

// A - C

// Add with carry, adds the carry flag and a memory value to the accumulator and
// set proper flags.
void CPU_6502::ADC(uint16_t addr) {

  // Get value and add
  uint8_t val = READ(addr);
  uint16_t tmp = A + val + static_cast<uint8_t>(GET_FLAG(STATUS_FLAG::CARRY));

  // Set carry flag if unsigned overflow occured
  SET_FLAG(STATUS_FLAG::CARRY, (tmp > 0xFF));

  // Basically, if you add two numbers of the same sign and the result is a
  // different sign (ex. postitive + postitive = negative), then overflow
  // occured. (A ^ tmp) checks if the result is a different sign than A, and
  // (val ^ tmp) checks if the result is a different sign than the memory value
  // added to A. ANDing those two together checks if the result is a different
  // sign than both of them, and & 0x80 gets the sign bit.
  bool overflow = ((A ^ tmp) & (val ^ tmp)) & 0x80;
  SET_FLAG(STATUS_FLAG::OVERFLOW, overflow);

  // Set neg and zero flags, finally set A
  SET_FLAG(STATUS_FLAG::ZERO, ((tmp & 0x00FF) == 0x0000));
  SET_FLAG(STATUS_FLAG::NEG, (tmp & 0x80));
  A = tmp & 0x00FF;
}

// Bitwise AND, also set flags
void CPU_6502::AND(uint16_t addr) {

  A &= READ(addr);

  SET_FLAG(STATUS_FLAG::ZERO, (A == 0x00));
  SET_FLAG(STATUS_FLAG::NEG, (A & 0x80));
}

// Arithmetic shift left, one of the only 4 operations to use the accumulator
// addressing mode, so we check for that. The carry flag is set to bit 7
// pre-shift, then the val is left shifted 1 bit and the proper flags are set.
void CPU_6502::ASL(uint16_t addr) {

  // If accumulator addr mode
  if (CURRENT_OPERATION == 0x0A) {

    // Set carry flag to bit 7 pre-shift
    SET_FLAG(STATUS_FLAG::CARRY, (A & 0x80));

    A <<= 1;

    SET_FLAG(STATUS_FLAG::ZERO, (A == 0x00));
    SET_FLAG(STATUS_FLAG::NEG, (A & 0x80));

  }

  else {

    uint8_t val = READ(addr);
    // Set carry flag to bit 7 pre-shift
    SET_FLAG(STATUS_FLAG::CARRY, (val & 0x80));

    val <<= 1;

    SET_FLAG(STATUS_FLAG::ZERO, (val == 0x00));
    SET_FLAG(STATUS_FLAG::NEG, (val & 0x80));

    WRITE(addr, val);
  }
}

//==========================
// BRANCH OPERATIONS - basically just calls the branch helper function
//==========================

void CPU_6502::BCC(uint16_t addr) {
  BRANCH(addr, !(STATUS_REGISTER & STATUS_FLAG::CARRY));
} // Branch if carry clear
void CPU_6502::BCS(uint16_t addr) {
  BRANCH(addr, STATUS_REGISTER & STATUS_FLAG::CARRY);
} // Branch if carry set
void CPU_6502::BEQ(uint16_t addr) {
  BRANCH(addr, STATUS_REGISTER & STATUS_FLAG::ZERO);
} // Branch if equal
void CPU_6502::BMI(uint16_t addr) {
  BRANCH(addr, STATUS_REGISTER & STATUS_FLAG::NEG);
} // Branch if minus
void CPU_6502::BNE(uint16_t addr) {
  BRANCH(addr, !(STATUS_REGISTER & STATUS_FLAG::ZERO));
} // Branch if not equal
void CPU_6502::BPL(uint16_t addr) {
  BRANCH(addr, !(STATUS_REGISTER & STATUS_FLAG::NEG));
} // Branch if plus
void CPU_6502::BVC(uint16_t addr) {
  BRANCH(addr, !(STATUS_REGISTER & STATUS_FLAG::OVERFLOW));
} // Branch if overflow clear
void CPU_6502::BVS(uint16_t addr) {
  BRANCH(addr, STATUS_REGISTER & STATUS_FLAG::OVERFLOW);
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
  SET_FLAG(STATUS_FLAG::INT_DISABLE, true);
  SET_FLAG(STATUS_FLAG::B_FLAG, true);

  // Push status and clear b flag
  PUSH(STATUS_REGISTER);
  SET_FLAG(STATUS_FLAG::B_FLAG, false);

  // Set PC
  PC = IRQ_VECTOR;
}

// ANDs the accumulator with a memory value but does not affect any registers,
// just sets flags.
void CPU_6502::BIT(uint16_t addr) {

  uint8_t val = READ(addr);
  uint8_t temp = A & val;

  SET_FLAG(STATUS_FLAG::ZERO, (temp == 0x00));
  SET_FLAG(STATUS_FLAG::NEG, (val & 0x80));
  SET_FLAG(STATUS_FLAG::OVERFLOW, (val & 0x40));
}

//==========================
// CLEAR OPERATIONS - basically just calls the flag helper function
//==========================

// Clear carry
void CPU_6502::CLC(uint16_t addr) { SET_FLAG(STATUS_FLAG::CARRY, false); }
// Clear decimal
void CPU_6502::CLD(uint16_t addr) { SET_FLAG(STATUS_FLAG::DECIMAL, false); }
// Clear interrupt disable
void CPU_6502::CLI(uint16_t addr) { SET_FLAG(STATUS_FLAG::INT_DISABLE, false); }
// Clear overflow
void CPU_6502::CLV(uint16_t addr) { SET_FLAG(STATUS_FLAG::OVERFLOW, false); }

// Compare A register to a value in memory and set flags, no register values are
// changed
void CPU_6502::CMP(uint16_t addr) {

  uint8_t val = READ(addr);
  SET_FLAG(STATUS_FLAG::ZERO, (A == val));
  SET_FLAG(STATUS_FLAG::CARRY, (A >= val));
  SET_FLAG(STATUS_FLAG::NEG, ((A - val) & 0x80));
}
// Compare X register to a value in memory
void CPU_6502::CPX(uint16_t addr) {

  uint8_t val = READ(addr);
  SET_FLAG(STATUS_FLAG::ZERO, (X == val));
  SET_FLAG(STATUS_FLAG::CARRY, (X >= val));
  SET_FLAG(STATUS_FLAG::NEG, ((X - val) & 0x80));
}
// Compare Y register to a value in memory
void CPU_6502::CPY(uint16_t addr) {

  uint8_t val = READ(addr);
  SET_FLAG(STATUS_FLAG::ZERO, (Y == val));
  SET_FLAG(STATUS_FLAG::CARRY, (Y >= val));
  SET_FLAG(STATUS_FLAG::NEG, ((Y - val) & 0x80));
}

//==========================
// DECREMENT OPERATIONS - increments registers/values in memory and sets flags
//==========================

// Decrement memory and set flags
void CPU_6502::DEC(uint16_t addr) {

  if (CURRENT_OPERATION == 0xDE) {
    cout << "TEST:" << uppercase << hex << static_cast<int>(addr);
  }

  uint8_t value = (READ(addr) - 1) & 0x00FF;
  if (CURRENT_OPERATION == 0xDE) {
    cout << "VAL:" << uppercase << hex << static_cast<int>(value);
  }
  WRITE(addr, value);
  SET_FLAG(STATUS_FLAG::ZERO, (value == 0x00));
  SET_FLAG(STATUS_FLAG::NEG, (value & 0x80));
}
// Decrement X register and set flags
void CPU_6502::DEX(uint16_t addr) {

  X--;
  SET_FLAG(STATUS_FLAG::ZERO, (X == 0x00));
  SET_FLAG(STATUS_FLAG::NEG, (X & 0x80));
}
// Decrement Y register and set flags
void CPU_6502::DEY(uint16_t addr) {

  Y--;
  SET_FLAG(STATUS_FLAG::ZERO, (Y == 0x00));
  SET_FLAG(STATUS_FLAG::NEG, (Y & 0x80));
}

// Bitwise exclusive OR and set flags
void CPU_6502::EOR(uint16_t addr) {

  A ^= READ(addr);
  SET_FLAG(STATUS_FLAG::ZERO, (A == 0x00));
  SET_FLAG(STATUS_FLAG::NEG, (A & 0x80));
}

//==========================
// INCREMENT OPERATIONS - increments registers/values in memory and sets flags
//==========================

// Increment memory and set flags
void CPU_6502::INC(uint16_t addr) {
  uint8_t value = (READ(addr) + 1) & 0x00FF;
  WRITE(addr, value);
  SET_FLAG(STATUS_FLAG::ZERO, (value == 0x00));
  SET_FLAG(STATUS_FLAG::NEG, (value & 0x80));
}
// Increment X register and set flags
void CPU_6502::INX(uint16_t addr) {
  X++;
  SET_FLAG(STATUS_FLAG::ZERO, (X == 0x00));
  SET_FLAG(STATUS_FLAG::NEG, (X & 0x80));
}
// Increment Y register and set flags
void CPU_6502::INY(uint16_t addr) {
  Y++;
  SET_FLAG(STATUS_FLAG::ZERO, (Y == 0x00));
  SET_FLAG(STATUS_FLAG::NEG, (Y & 0x80));
}

//==========================
// JUMP OPERATIONS - basically just sets the PC to a different address in memory
//==========================
void CPU_6502::JMP(uint16_t addr) { PC = addr; } // Jump
// Jump to subroutine, push the PC to the stack then set the PC
void CPU_6502::JSR(uint16_t addr) {

  // NOTE: Since the PC is already incremented by the absolute addressing mode
  // function, I decrement it here before pushing (since JSR pushed the last
  // byte of the current operation, not the first byte of the next one.)

  // Push hi byte first
  PUSH(((PC - 1) & 0xFF00) >> 8);
  // then lo byte
  PUSH((PC - 1) & 0x00FF);

  PC = addr;
}

//==========================
// LOAD OPERATIONS - basically just loads registers with a value from memory
//==========================

// Loads memory value into the accumulator and sets flags
void CPU_6502::LDA(uint16_t addr) {

  A = READ(addr);
  SET_FLAG(STATUS_FLAG::ZERO, (A == 0x00));
  SET_FLAG(STATUS_FLAG::NEG, (A & 0x80));
}
// Loads memory value into the X register and sets flags
void CPU_6502::LDX(uint16_t addr) {

  X = READ(addr);
  SET_FLAG(STATUS_FLAG::ZERO, (X == 0x00));
  SET_FLAG(STATUS_FLAG::NEG, (X & 0x80));
}
// Loads memory value into the Y register and sets flags
void CPU_6502::LDY(uint16_t addr) {

  Y = READ(addr);
  SET_FLAG(STATUS_FLAG::ZERO, (Y == 0x00));
  SET_FLAG(STATUS_FLAG::NEG, (Y & 0x80));
}

// Logical shift right, one of the only 4 operations to use the accumulator
// addressing mode, so we check for that. The carry flag is set to bit 0
// pre-shift, then the val is right shifted 1 bit and the proper flags are set.
void CPU_6502::LSR(uint16_t addr) {

  // If accumulator addr mode
  if (CURRENT_OPERATION == 0x4A) {

    // Set carry flag to bit 0 pre-shift
    SET_FLAG(STATUS_FLAG::CARRY, (A & 0x01));

    A >>= 1;

    SET_FLAG(STATUS_FLAG::ZERO, (A == 0x00));

  }

  else {

    uint8_t val = READ(addr);
    // Set carry flag to bit 0 pre-shift
    SET_FLAG(STATUS_FLAG::CARRY, (val & 0x01));

    val >>= 1;

    SET_FLAG(STATUS_FLAG::ZERO, (val == 0x00));

    WRITE(addr, val);
  }
  // Clear negative flag since bit 7 will always be 0 after the right shift
  SET_FLAG(STATUS_FLAG::NEG, false);
}

// M - T

void CPU_6502::NOP(uint16_t addr) { return; } // No operation

// Bitwise OR and set flags
void CPU_6502::ORA(uint16_t addr) {

  A |= READ(addr);
  SET_FLAG(STATUS_FLAG::ZERO, (A == 0x00));
  SET_FLAG(STATUS_FLAG::NEG, (A & 0x80));
}

// Stack operations

// Push A to stack
void CPU_6502::PHA(uint16_t addr) { PUSH(A); }
// Sets B flag and pushes status to stack
void CPU_6502::PHP(uint16_t addr) { PUSH(STATUS_REGISTER | 0x10); }
// Pull A from the stack and set flags
void CPU_6502::PLA(uint16_t addr) {

  A = PULL();
  SET_FLAG(STATUS_FLAG::ZERO, (A == 0x00));
  SET_FLAG(STATUS_FLAG::NEG, (A & 0x80));
}

// Pull processor status from stack and clear b flag/set unused bit
void CPU_6502::PLP(uint16_t addr) { STATUS_REGISTER = (PULL() & ~0x10) | 0x20; }

// Q - Z

// Rotate left, similar to ASL but the carry is shifted into bit 0 and bit 7 is
// shifted into the carry. This operation also can use the accumulator
// addressing mode, so we check for that.
void CPU_6502::ROL(uint16_t addr) {

  // If accumulator addr mode
  if (CURRENT_OPERATION == 0x2A) {

    // Save tmp carry value, will impliciy return 0x01 if set
    uint8_t tmp_carry = GET_FLAG(STATUS_FLAG::CARRY);

    // Set carry flag to bit 7 pre-shift
    SET_FLAG(STATUS_FLAG::CARRY, (A & 0x80));

    A <<= 1;

    // Set bit 0 to old carry
    A |= tmp_carry;

    // Set flags
    SET_FLAG(STATUS_FLAG::ZERO, (A == 0x00));
    SET_FLAG(STATUS_FLAG::NEG, (A & 0x80));

  }

  else {

    // Save tmp carry value, will impliciy return 0x01 if set
    uint8_t tmp_carry = GET_FLAG(STATUS_FLAG::CARRY);

    uint8_t val = READ(addr);
    // Set carry flag to bit 7 pre-shift
    SET_FLAG(STATUS_FLAG::CARRY, (val & 0x80));

    val <<= 1;

    // Set bit 0 to old carry
    val |= tmp_carry;

    // Set flags
    SET_FLAG(STATUS_FLAG::ZERO, (val == 0x00));
    SET_FLAG(STATUS_FLAG::NEG, val & 0x80);

    WRITE(addr, val);
  }
}

// Rotate right, similar to LSR but the carry is shifted into bit 7 and bit 0 is
// shifted into the carry. This operation also can use the accumulator
// addressing mode, so we check for that.
void CPU_6502::ROR(uint16_t addr) {

  // If accumulator addr mode
  if (CURRENT_OPERATION == 0x6A) {

    // Save tmp carry value, will impliciy return 0x01 if set
    bool tmp_carry = GET_FLAG(STATUS_FLAG::CARRY);

    // Set carry flag to bit 0 pre-shift
    SET_FLAG(STATUS_FLAG::CARRY, (A & 0x01));

    A >>= 1;

    // Set bit 7 to old carry
    A |= (tmp_carry << 7);

    // Set flags
    SET_FLAG(STATUS_FLAG::ZERO, (A == 0x00));
    SET_FLAG(STATUS_FLAG::NEG, (A & 0x80));

  }

  else {

    // Save tmp carry value, will impliciy return 0x01 if set
    uint8_t tmp_carry = GET_FLAG(STATUS_FLAG::CARRY);

    uint8_t val = READ(addr);
    // Set carry flag to bit 0 pre-shift
    SET_FLAG(STATUS_FLAG::CARRY, (val & 0x01));

    val >>= 1;

    // Set bit 7 to old carry
    val |= (tmp_carry << 7);

    // Set flags
    SET_FLAG(STATUS_FLAG::ZERO, (val == 0x00));
    SET_FLAG(STATUS_FLAG::NEG, val & 0x80);

    WRITE(addr, val);
  }
}

//==========================
// RETURN OPERATIONS - pull the PC from the stack
//==========================

// Return from interrupt, pulls the status register, then the PC (lo byte first)
// from the stack
void CPU_6502::RTI(uint16_t addr) {

  STATUS_REGISTER = (PULL() & ~0x10) | 0x20;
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

// Subtract with carry, subtracts the carry flag and a memory value to the
// accumulator and sets proper flags.
void CPU_6502::SBC(uint16_t addr) {

  // Get value and subtract
  uint16_t val = static_cast<uint16_t>(READ(addr)) ^
                 0x00FF; // Invert lower bits, 1 isn't added here (two's
                         // complement) because the carry flag provides the 1.
                         // In the case where the carry flag is clear,

  // two's complement = invert the bits and add 1 to get the negative of a
  // number, since val is already inverted, adding the carry(if set) completes
  // the process.
  int16_t tmp = A + val + static_cast<uint8_t>(GET_FLAG(STATUS_FLAG::CARRY));

  // Set carry flag if unsigned underflow occured
  SET_FLAG(STATUS_FLAG::CARRY, (tmp > 0xFF));

  // Overflow works the same as in ADC
  bool overflow = ((A ^ tmp) & (val ^ tmp)) & 0x80;
  SET_FLAG(STATUS_FLAG::OVERFLOW, overflow);

  // Set neg and zero flags, finally set A
  SET_FLAG(STATUS_FLAG::ZERO, ((tmp & 0x00FF) == 0x0000));
  SET_FLAG(STATUS_FLAG::NEG, (tmp & 0x80));
  A = tmp & 0x00FF;
}

//==========================
// SET OPERATIONS - basically just calls the flag helper function
//==========================

// Set carry
void CPU_6502::SEC(uint16_t addr) { SET_FLAG(STATUS_FLAG::CARRY, true); }
// Set decimal
void CPU_6502::SED(uint16_t addr) { SET_FLAG(STATUS_FLAG::DECIMAL, true); }
// Set interrupt disable
void CPU_6502::SEI(uint16_t addr) { SET_FLAG(STATUS_FLAG::INT_DISABLE, true); }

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
  SET_FLAG(STATUS_FLAG::ZERO, (X == 0x00));
  SET_FLAG(STATUS_FLAG::NEG, (X & 0x80));
}
// Transfer accumulator value to the Y register and set flags
void CPU_6502::TAY(uint16_t addr) {

  Y = A;
  SET_FLAG(STATUS_FLAG::ZERO, (Y == 0x00));
  SET_FLAG(STATUS_FLAG::NEG, (Y & 0x80));
}
// Transfer stack pointer value to the X register and set flags
void CPU_6502::TSX(uint16_t addr) {

  X = SP;
  SET_FLAG(STATUS_FLAG::ZERO, (X == 0x00));
  SET_FLAG(STATUS_FLAG::NEG, (X & 0x80));
}
// Transfer X register value to the accumulator and set flags
void CPU_6502::TXA(uint16_t addr) {

  A = X;
  SET_FLAG(STATUS_FLAG::ZERO, (A == 0x00));
  SET_FLAG(STATUS_FLAG::NEG, (A & 0x80));
}

// Transfer X register value to the stack pointer
void CPU_6502::TXS(uint16_t addr) { SP = X; }

// Transfer Y register value to the accumulator and set flags
void CPU_6502::TYA(uint16_t addr) {

  A = Y;
  SET_FLAG(STATUS_FLAG::ZERO, (A == 0x00));
  SET_FLAG(STATUS_FLAG::NEG, (A & 0x80));
}
