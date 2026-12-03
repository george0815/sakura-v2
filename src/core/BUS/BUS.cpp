#include "BUS.h"
#include <cstdint>

//==========================
//
// TODO: Add more comments
//
//
//
//
//
//==========================

using namespace std;

//==========================
// CONNECTING HARDWARE
//==========================

// Connects the cartridge to the bus and loads the PRG and CHR ROM and RAM (if
// present)
void BUS::CONNECT_CART(CART *cart) { ROM_CART = cart; }

// Connects CPU to the bus
void BUS::CONNECT_CPU(CPU_6502 *cpu) { CPU = cpu; }

// Connects PPU to the BUS
void BUS::CONNECT_PPU(PPU_RP2C0X *ppu) { PPU = ppu; }

//==========================
// READING AND WRITING
//==========================

// TODO: Add more comments
uint8_t BUS::READ(uint16_t addr) {

  uint8_t data = 0x00;

  // If address falls into the CART range
  if (ROM_CART->CART_CPU_READ(addr, data) == 0) {
  }
  return data;
}
