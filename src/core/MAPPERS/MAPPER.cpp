#include "MAPPER.h"
#include <cstdint>

// Sets the rom units, this is read from bytes 4,5, and 9 (NES 2.0), or just
// bytes 4 and 5 (iNES)
// Amount of rom units/banks is needed for mirroring. (For example, if 1 16KB
// bank, address is mirrored every 16KB/0x4000, 0x3FFF mask) uses_chr_ram is
// needed because data doesn't get written if CHR ROM is used.
MAPPER::MAPPER(uint8_t prg_rom_units, uint8_t chr_rom_units,
               bool uses_chr_ram) {

  PRG_ROM_UNITS = prg_rom_units;
  CHR_ROM_UNITS = chr_rom_units;
  USES_CHR_RAM = uses_chr_ram;
}

// Stubs, implementation is not necessarry for base MAPPER class
MAPPER::~MAPPER() {}
void MAPPER::MAPPER_RESET() {}
int MAPPER::IRQ_STATE() { return 0; }
void MAPPER::IRQ_CLEAR() {}
