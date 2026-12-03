#include "MAPPER_0.h"
#include <cstdint>

// NOTE: With the exception of Family BASIC (a famicom game), mappaer 0 roms do
// not use the 8KB WRAM/PRG RAM, this is why there is no handling for $6000 -
// $7FFF

// Constructor just sets the rom units, so leave blank and just call base class
// constructor
MAPPER_0::MAPPER_0(uint8_t prg_rom_units, uint8_t chr_rom_units,
                   bool uses_chr_ram)
    : MAPPER(prg_rom_units, chr_rom_units, uses_chr_ram) {}

// Stubs for reset and destructor
void MAPPER_0::MAPPER_RESET() {}
MAPPER_0::~MAPPER_0() {}

// Translates the address that the CPU is trying to access into the PRG ROM
// offset
int MAPPER_0::MAPPER_CPU_READ(uint16_t addr, uint32_t &mapped_addr,
                              uint8_t &data) {

  // If addresss is in the cart's range, map it and return the mapped addr
  if (addr >= 0x8000 && addr <= 0xFFFF) {
    // If the PRG ROM has more than 1 16KB unit/bank, then mirror it every 32kb
    // (0x7FFF is a 32kb mask), if it only has 1 16Kb bank/unit then mirror is
    // every 16KB (3FFF)

    // If PRG ROM is 16KB, addr $8000 maps to $0000, and $BFFF maps to $3FFF,
    // addresses >= $C000 get mirrored, so $C000 also maps to $0000, and $FFFF
    // maps to $3FFFF If PRG ROM is 32KB, addr $8000 becomes $0000, and $BFFF
    // becomes 3FFF
    mapped_addr = (PRG_ROM_UNITS > 1) ? addr & 0x7FFF : addr & 0x3FFF;
    return 0;
  }
  // Otherwise return -1, as the CPU is addressing something else on the BUS
  return -1;
}
// Same logic as mapped_CPU_READ
int MAPPER_0::MAPPER_CPU_WRITE(uint16_t addr, uint32_t &mapped_addr,
                               uint8_t data) {
  if (addr >= 0x8000 && addr <= 0xFFFF) {
    // If the PRG ROM has more than 1 16KB unit/bank, then mirror it every 32kb
    mapped_addr = (PRG_ROM_UNITS > 1) ? addr & 0x7FFF : addr & 0x3FFF;
    return 0;
  }
  return -1;
}

// No mapping is required for the PPU here, so the address is mapped as-is if it
// falls into the addressable range
int MAPPER_0::MAPPER_PPU_READ(uint16_t addr, uint32_t &mapped_addr) {

  // 0x0000 - 0x1FFF is normally mapped to the 8KB CHR ROM or CHR RAM (depending
  // on which is present)
  if (addr >= 0x0000 && addr <= 0x1FFF) {
    mapped_addr = addr;
    return 0;
  }
  return -1;
}

int MAPPER_0::MAPPER_PPU_WRITE(uint16_t addr, uint32_t &mapped_addr) {

  // Same logic as mapped_CPU_READ, however data only gets written if CHR RAM is
  // being used. (Typically if there is no CHR ROM, CHR RAM is used)
  if (addr >= 0x0000 && addr <= 0x1FFF && CHR_ROM_UNITS == 0) {
    mapped_addr = addr;
    return 0;
  }
  return -1;
}
