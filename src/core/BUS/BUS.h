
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

  // PRG ROM
  vector<uint8_t> *PRG_ROM;
};
