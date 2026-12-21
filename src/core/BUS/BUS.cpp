#include "BUS.h"
#include "CPU/CPU_6502.h"
#include <cstdint>

//==========================
//
// The bus is where all hardware components connect to (ie: CPU, PPU, RAM, etc)
//
// The CPU_6502's read/write functions call the BUS's read/write functions and
// depending on what range the address is in, the BUS will call one of the
// read/write functions on the cart (well, it will always call it, but if the
// address is not in the cart's range -1 will be return, and the bus will
// read/write to some other component like the system RAM or the PPU) or
// read/write data to other components on the BUS.
//
// The memory map/addressable ranges of the CPU are as follows: TODO:
// $0000 - $07FF, 2KB (0x800) internal RAM
// $0800 - $0FFF, 2KB (0x800) mirrors the internal RAM address range
// $1000 - $17FF, 2KB (0x800) mirrors the internal RAM address range
// $1800 - $1FFF, 2KB (0x800) mirrors the internal RAM address range
// $2000 - $2007, 8B (0x08) NES PPU registers
// $2008 - $3FFF, 7.992KB (0x1FF8) mirrors NES PPU registers range
// $4000 - $4017, NES AP and IO registers
// $4018 - $401F, APU and I/O functionality (usually disabled)
// $4020 - $FFFF, unmapped, available for cart use (see below)
// $6000 - $7FFF, 8KB (0x2000) cart ram (when present)
// $8000 - $FFFF, 32KB (0x2000) cart rom and mapper registers
//==========================

using namespace std;

//==========================
// CONNECTING HARDWARE
//==========================

// Connects the cartridge to the bus. PRG ROM/RAM and CHR ROM/RAM is access
// through the cart's read/write functions.
void BUS::CONNECT_CART(CART *cart) { ROM_CART = cart; }

// Connects CPU to the bus. CPU calls the bus's read/write functions.
void BUS::CONNECT_CPU(CPU_6502 *cpu) { CPU = cpu; }

// Connects PPU to the bus. NOTE: Haven't started on the PPU yet so the PPU
// currently doesn't do anything
void BUS::CONNECT_PPU(PPU_RP2C0X *ppu) { PPU = ppu; }

//==========================
// READING AND WRITING
//=========================

// Given an address, read data from the component that the addressable range
// maps to and return it. First the read function on the cart is called. If the
// address does not fall into the cart's address range then it returns -1, and
// data is read from another component.
uint8_t BUS::READ(uint16_t addr) {

  // Will be passed as ref to cart so declare it here
  uint8_t data = 0x00;

  // If address falls into the CART range
  if (ROM_CART->CART_CPU_READ(addr, data) == 0) {
  }
  // CPU internal RAM
  else if (addr >= 0x0000 & addr <= 0x1FFF) {
    data = CPU_RAM[addr & 0x07FF]; // & 0x07FF mirrors addr every 2kb
  }
  return data;
}

// Given an address, write data to the component that the addressable range
// maps to. First the write function on the cart is called. If the
// address does not fall into the cart's address range then it returns -1, and
// data is written to another component.
void BUS::WRITE(uint16_t addr, uint8_t data) {

  // If address falls into the CART range
  if (ROM_CART->CART_CPU_WRITE(addr, data) == 0) {
  }
  // CPU internal RAM
  else if (addr >= 0x0000 & addr <= 0x1FFF) {
    CPU_RAM[addr & 0x07FF] = data; // & 0x07FF mirrors addr every 2kb
  }
}

//==========================
// MISC FUNCTIONS
//==========================

void BUS::CLOCK() {

  // Clock PPU
  PPU->CLOCK();

  // Clock CPU every 3 cycles (PPU runs 3 times faster than the CPU, so the CPU
  // clock function is only called 1/3rd of the time)
  if (TOTAL_CLOCK_COUNT % 3 == 0) {
    CPU->CLOCK();
  }
}
