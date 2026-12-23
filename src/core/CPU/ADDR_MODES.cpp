#include "CPU_6502.h"
#include <cstdint>
#include <iostream>

/*
 * The 6502 contains 13 addressing modes in total, including 6 indexed (using
 * the X and Y registers) and 7 unindexed.
 *
 * The purpose of addressing modes is to determine how to get, and return, the
 * operand of an operation. So for example in the case of Accumulator, the
 * operand is the Accumulator. In the case of Immediate addressing, the operand
 * is the 16 bit value that the PC is pointing to.
 *
 * */

/*---------------------------------
 * INDEXED ADDRESSING MODES
---------------------------------*/

// This addressing mode functions similarly to the normal zero page addressing
// mode, but the contexts of the X register are added to the address, before
// being mirrored 256 bytes.
uint16_t CPU_6502::ZERO_PAGE_INDEXED_X() {

  // Get the initial offset into the zero page
  uint8_t initial_offset = READ(PC++);
  CURRENT_CPU_STATE.OPERAND_BYTES.push_back(
      initial_offset); // Add operand byte for logging

  // Add the contents of the X register
  uint16_t new_addr = initial_offset + X;
  // Mirror every 256 bytes/get just the remainder
  return (new_addr & 0x00FF);
}

// This addressing mode functions similarly to the normal zero page addressing
// mode, but the contexts of the Y register are added to the address, before
// being mirrored 256 bytes.
uint16_t CPU_6502::ZERO_PAGE_INDEXED_Y() {

  // Get the initial offset into the zero page
  uint8_t initial_offset = READ(PC++);
  CURRENT_CPU_STATE.OPERAND_BYTES.push_back(
      initial_offset); // Add operand byte for logging

  // Add the contents of the X register
  uint16_t new_addr = initial_offset + Y;
  // Mirror every 256 bytes/get just the remainder
  return (new_addr & 0x00FF);
}

// The same as absolute addressing, but the contents of the X register are added
// to the constructed address. If a page is crossed, add an additional cycle.
uint16_t CPU_6502::ABSOLUTE_INDEXED_X() {

  // Get lo byte
  uint8_t lo_byte = READ(PC++);
  CURRENT_CPU_STATE.OPERAND_BYTES.push_back(lo_byte); // Add for logging

  // Get hi byte
  uint8_t hi_byte = READ(PC++);
  CURRENT_CPU_STATE.OPERAND_BYTES.push_back(hi_byte); // Add for logging

  // Construct pre and post X register addtion addresses to check for page
  // crossing
  uint16_t new_addr_pre_addition = (hi_byte << 8) | lo_byte;
  uint16_t new_addr_post_addition = new_addr_pre_addition + X;

  if (LOOKUP_TABLE[CURRENT_OPERATION].PAGE_CROSS_PENALTY &&
      ((new_addr_pre_addition & PAGE_MASK_FF00) !=
       (new_addr_post_addition &
        PAGE_MASK_FF00))) { // Page crossed, cycle penalty

    REMAINING_CYCLES++;
    TOTAL_CPU_CYCLES++;
  }

  // return final address
  return new_addr_post_addition;
}

// The same as absolute addressing, but the contents of the Y register are added
// to the constructed address. If a page is crossed, add an additional cycle.
uint16_t CPU_6502::ABSOLUTE_INDEXED_Y() {

  // Get lo byte
  uint8_t lo_byte = READ(PC++);
  CURRENT_CPU_STATE.OPERAND_BYTES.push_back(lo_byte); // Add for logging
  // Get hi byte
  uint8_t hi_byte = READ(PC++);
  CURRENT_CPU_STATE.OPERAND_BYTES.push_back(hi_byte); // Add for logging

  // Construct pre and post Y register addtion addresses to check for page
  // crossing
  uint16_t new_addr_pre_addition = (hi_byte << 8) | lo_byte;
  uint16_t new_addr_post_addition = new_addr_pre_addition + Y;

  if (LOOKUP_TABLE[CURRENT_OPERATION].PAGE_CROSS_PENALTY &&
      ((new_addr_pre_addition & PAGE_MASK_FF00) !=
       (new_addr_post_addition &
        PAGE_MASK_FF00))) { // Page crossed, cycle penalty

    REMAINING_CYCLES++;
    TOTAL_CPU_CYCLES++;
  }

  // return final address
  return new_addr_post_addition;
}

// First we get operand byte from the byte immediately following the opcode, we
// then use that to index into that zero page and construct a new address. In
// contrast to indirect indexed Y addressing, the contents of the X register are
// added to the bytes used to retrieve the hi/lo bytes BEFORE reading, rather
// than after the address is constructed.
uint16_t CPU_6502::INDEXED_INDIRECT_X() {

  // Get operand byte
  uint8_t operand_byte = READ(PC++);

  // Add contents of X reg to operand byte then mirror
  uint8_t tmp = (operand_byte + X) & 0x00FF;
  // Get lo byte
  uint8_t lo_byte = READ(tmp);
  CURRENT_CPU_STATE.OPERAND_BYTES.push_back(lo_byte); // Add for logging

  // Same thing as above, but also add 1
  tmp = (operand_byte + X + 1) & 0x00FF;
  // Get lo byte
  uint8_t hi_byte = READ(tmp);
  CURRENT_CPU_STATE.OPERAND_BYTES.push_back(hi_byte); // Add for logging

  // Construct and return final address
  uint16_t final_addr = (hi_byte << 8) | lo_byte;
  return final_addr;
}

// First we get operand byte from the byte immediately following the opcode, we
// then use that to index into that zero page and construct a new address, where
// finally the contents of the Y register are added to it. Cycle penalty for
// page crossing.
uint16_t CPU_6502::INDIRECT_INDEXED_Y() {

  // Get operand byte
  uint16_t operand_byte = READ(PC++);
  CURRENT_CPU_STATE.OPERAND_BYTES.push_back(operand_byte); // Add for logging

  // Get lo byte
  uint16_t lo_byte = READ(operand_byte & 0x00FF);
  CURRENT_CPU_STATE.OPERAND_BYTES.push_back(lo_byte); // Add for logging

  // Get hi byte and mirror it every 256 bytes (zero page)
  uint16_t hi_byte = (READ((operand_byte + 1) & 0x00FF));
  CURRENT_CPU_STATE.OPERAND_BYTES.push_back(hi_byte); // Add for logging

  // Construct pre and post Y register addtion addresses to check for page
  // crossing
  uint16_t new_addr_pre_addition = ((hi_byte << 8) | lo_byte);
  uint16_t new_addr_post_addition = new_addr_pre_addition + Y;

  if (LOOKUP_TABLE[CURRENT_OPERATION].PAGE_CROSS_PENALTY &&
      ((new_addr_pre_addition & PAGE_MASK_FF00) !=
       (new_addr_post_addition &
        PAGE_MASK_FF00))) { // Page crossed, cycle penalty

    REMAINING_CYCLES++;
    TOTAL_CPU_CYCLES++;
  }

  // return final address
  return new_addr_post_addition;
}

/*---------------------------------
 * OTHER ADDRESSING MODES
---------------------------------*/

// No address operand, operations that use implied/implicit addressing operate
// without an operand, or simply set/clear a flag.
uint16_t CPU_6502::IMPLIED() { return 0x0; }

// Operates directly on the accumulator. Accumulator addressing is handled in
// the functions for operations that can potentially be executed with this
// addressing mode, so here just returning 0x0 is fine.
uint16_t CPU_6502::ACCUMULATOR() { return 0x0; }

// Uses the byte fetch directly using the programming counter as the operand
// itself.
uint16_t CPU_6502::IMMEDIATE() { return PC++; }

// Fetches an address from the zero page (the first addressable page). The NES
// addressable memory range is made up of 256 pages, each with 256 bytes. So the
// hi byte can be considered the page, with the lo byte being the offset into
// that page. With zero page addressing, only the offset/ lo byte is needed
// (since we know that were addressing the zero page).
uint16_t CPU_6502::ZERO_PAGE() {
  return READ(PC++);
} // In this case the return will undergo zero-extension, so no need to cast

// Abosulte addressing constructs an address from the 2 bytes following the
// opcode. Little endian so lo byte first, hi byte second.
uint16_t CPU_6502::ABSOLUTE() {

  // Get lo byte
  uint8_t lo_byte = READ(PC++);
  CURRENT_CPU_STATE.OPERAND_BYTES.push_back(lo_byte); // Add for logging
  // Get hi byte
  uint8_t hi_byte = READ(PC++);
  CURRENT_CPU_STATE.OPERAND_BYTES.push_back(hi_byte); // Add for logging

  // Construct address and return
  return (hi_byte << 8) | lo_byte;
}

// Exclusive to branch instructions, the next byte retrieved using the program
// counter is a signed offset that will be applied to the PC
uint16_t CPU_6502::RELATIVE() {

  int8_t offset = static_cast<int8_t>(READ(PC++));   // get value as signed int
  CURRENT_CPU_STATE.OPERAND_BYTES.push_back(offset); // Add for logging
  //  Apply to PC and return
  return (PC + offset);
}

// 2 bytes are read to form the address to the lo byte of the actual address
// that will be used. This addressing mode is only used by JMP, thus the bug is
// handled here rather than in the JMP function.
uint16_t CPU_6502::INDIRECT() {

  // Construct pointer to actual address
  uint8_t pointer_lo_byte = READ(PC++);
  CURRENT_CPU_STATE.OPERAND_BYTES.push_back(pointer_lo_byte); // Add for logging
  uint8_t pointer_hi_byte = READ(PC++);
  CURRENT_CPU_STATE.OPERAND_BYTES.push_back(pointer_hi_byte); // Add for logging
  uint16_t pointer_addr = (pointer_hi_byte << 8) | pointer_lo_byte;

  // Get lo byte of actual address and declare final addr and hi byte vars
  uint8_t lo_byte = READ(pointer_addr);
  CURRENT_CPU_STATE.OPERAND_BYTES.push_back(lo_byte); // Add for logging
  uint8_t hi_byte = 0x00;
  uint16_t final_addr = 0x0000;

  // If the lo byte of the pointer is at a page boundary (0xFF), then to read
  // the hi byte of the actual address we need to cross a page boundary (for ex:
  // if the pointer is 0x70FF, we would read the lo byte of the actual address
  // using 0x70FF, then the hi byte using 0x7100 (0x70FF + 1)). However due to a
  // hardware bug, the lo byte of the address used to retrieve the hi byte of
  // the actual address wraps back to 0x00.
  if (pointer_lo_byte == 0xFF) { // Detect page boundary
    hi_byte = READ(pointer_addr & 0xFF00);
    CURRENT_CPU_STATE.OPERAND_BYTES.push_back(hi_byte); // Add for logging
  } else { // Proceed normally otherwise
    // Construct final address and return
    hi_byte = READ(pointer_addr + 1);
    CURRENT_CPU_STATE.OPERAND_BYTES.push_back(hi_byte); // Add for logging
  }
  final_addr = (hi_byte << 8) | lo_byte;

  return final_addr;
}
