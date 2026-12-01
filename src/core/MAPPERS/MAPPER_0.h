#include "MAPPER.h"
#include <cstdint>

class MAPPER_0 : public MAPPER {

public:
  MAPPER_0(uint8_t prg_rom_units, uint8_t chr_rom_units, bool uses_chr_ram);
  ~MAPPER_0();

  // Translates the address that the CPU is trying to access into the PRG ROM
  // offset
  int MAPPER_CPU_READ(uint16_t addr, uint32_t &mapper_addr,
                      uint8_t &data) override;
  int MAPPER_CPU_WRITE(uint16_t addr, uint32_t &mapper_addr,
                       uint8_t data) override;

  // Translates the address that the PPU is trying to access into the CHR ROM
  // offset
  int MAPPER_PPU_READ(uint16_t addr, uint32_t &mapper_addr) override;
  int MAPPER_PPU_WRITE(uint16_t addr, uint32_t &mapper_addr) override;

  // Reset
  void MAPPER_RESET() override;
};
