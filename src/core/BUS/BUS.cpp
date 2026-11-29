#include "BUS.h"

//==========================
//
//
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
void BUS::CONNECT_CART(CART *cart) {

  // Connect rom
  PRG_ROM = &cart->PRG_ROM;
  CHR_ROM = &cart->CHR_ROM;

  // Connect ram
  PRG_RAM = &cart->PRG_RAM;
  CHR_RAM = &cart->CHR_RAM;
}

// Connects CPU to the bus
void BUS::CONNECT_CPU(CPU_6502 *cpu) { CPU = cpu; }

// Connects PPU to the BUS
void BUS::CONNECT_PPU(PPU_RP2C0X *ppu) { PPU = ppu; }

//==========================
// READING AND WRITING
//==========================
