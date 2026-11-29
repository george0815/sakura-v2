
#include <cstdint>
#include <vector>

// hardware
#include "../CART/CART.h"
#include "../CPU/CPU_6502.h"
#include "../PPU/PPU_RP2C0X.h"

using namespace std;

class BUS {

public:
  // HARDWARE CONNECTED TO THE BUS

  // MOS 6502 CPU
  CPU_6502 *CPU;
  // Ricoh RP2C02/RP2C07
  PPU_RP2C0X *PPU;

  // Methods to connect hardware to bus;
  void CONNECT_CPU(CPU_6502 *cpu);
  void CONNECT_PPU(PPU_RP2C0X *ppu);
  void CONNECT_CART(CART *cart);

  // PRG ROM, initialized when the cart is connected to the bus
  vector<uint8_t> *PRG_ROM;
  // CHR ROM, initialized when the cart is connected to the bus
  vector<uint8_t> *CHR_ROM;

  // 2KB of internal RAM, range: $0000 - $07FF
  array<uint8_t, 2048> CPU_RAM;

  // PRG RAM (if used
  vector<uint8_t> *PRG_RAM;

  // CHR RAM (if used)
  vector<uint8_t> *CHR_RAM;

  // Writes to a location in memory, used also by the CPU
  void WRITE(uint16_t addr, uint8_t data);

  // Reads from a location in memory and returns the data at the address, used
  // also by the CPU
  uint8_t READ(uint16_t addr);
};
