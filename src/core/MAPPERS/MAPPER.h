#include <cstdint>
#include <stdint.h>
#include <sys/types.h>

using namespace std;

// Mapper implementation, huge credit to javidx9 (olc) for the overall structure
class MAPPER {

  // Nametable mirroring can sometimes be controlled by the mapper
  enum MAPPER_NAMETABLE_ARNGMT {

    HORIZONTAL,
    VERTICAL,
    SINGLE_SCREEN,
    FOUR_SCREEN

  };

public:
  // Contructor that inits rom units
  MAPPER(uint8_t prg_rom_units, uint8_t chr_rom_units, bool uses_chr_ram);
  ~MAPPER(); // Destructor

public:
  // Translates the address that the CPU is trying to access into the PRG ROM
  // offset
  virtual int MAPPER_CPU_READ(uint16_t addr, uint32_t &mapper_addr,
                              uint8_t &data) = 0;
  virtual int MAPPER_CPU_WRITE(uint16_t addr, uint32_t &mapper_addr,
                               uint8_t data) = 0;

  // Translates the address that the PPU is trying to access into the CHR ROM
  // offset
  virtual int MAPPER_PPU_READ(uint16_t addr, uint32_t &mapper_addr) = 0;
  virtual int MAPPER_PPU_WRITE(uint16_t addr, uint32_t &mapper_addr) = 0;

  // Reset
  virtual void MAPPER_RESET() = 0;

  // IRQ Handling
  virtual int IRQ_STATE();
  virtual void IRQ_CLEAR();

  // The amount of 8kb/16kb units that make up the PRG ROM/CHR ROM
  uint8_t PRG_ROM_UNITS;
  uint8_t CHR_ROM_UNITS;

  // Whether the rom uses CHR RAM, I use an explicit bool rather than just
  // checking the size of CHR ROM because some roms use both CHR RAM and CHR ROM
  bool USES_CHR_RAM;
};
