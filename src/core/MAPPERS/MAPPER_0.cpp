#include "MAPPER_0.h"
#include <cstdint>

// Constructor just sets the rom units, so leave blank and just call base class
// constructor
MAPPER_0::MAPPER_0(uint8_t prg_rom_units, uint8_t chr_rom_units)
    : MAPPER(prg_rom_units, chr_rom_units) {}

// Translates the address that the CPU is trying to access into the PRG ROM
// offset
int MAPPER_0::MAPPER_CPU_READ(uint16_t addr, uint32_t &mapper_addr,
                              uint8_t &data) {

  return 0x00;
}

int MAPPER_CPU_WRITE(uint16_t addr, uint32_t &mapper_addr, uint8_t data) {

  return 0x00;
}

// Translates the address that the PPU is trying to access into the CHR ROM
// offset
int MAPPER_PPU_READ(uint16_t addr, uint32_t &mapper_addr) { return 0x00; }

int MAPPER_PPU_WRITE(uint16_t addr, uint32_t &mapper_addr) { return 0x00; }
