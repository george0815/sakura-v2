#include "../core/BUS/BUS.h"
#include "../ui/state.h"
#include "CPU/CPU_6502.h"
#include <cassert>
#include <iostream>
#include <sys/types.h>

// TODO:: Do some more research on nestest.log, the RESET vector puts the PC at
// C004, but nestest.log's first instruction is at C000

/*
 * I was wondering how I was going to implement tests for the CPU and I
 * eventually landed on this.
 *
 * - Tests for helper functions such as the flag helper functions
 * - For opcodes/addresssing modes, I will load nestest.nes, and compare
 * the state of the CPU at a given instruction to the state of the CPU at the
 * same instruction in nestest.log. (A log of nestest.nes running on an accurate
 * emulator.)
 *
 * - For the CART, I will have it load some well-known roms and compare it to
 * its known values (for ex, load Super Mario Bros 3 and assert MAPPER_NUMBER
 * == 4).
 *
 * - Still wondering on what to do for the PPU but that's a problem for a future
 * Hunter
 * */

using namespace std;     // cout
using namespace UIState; // cout
int main() {

  //===============================
  // CART TESTS
  //===============================

  // Set up i18n
  I18nObject.loadLocaleFromFile("en.json");
  I18nObject.loadLocaleFromFile("jp.json");
  I18nObject.setLocale(LocaleEntries[0]); // english, 1 for japanese

  // Rom paths
  string smb = "roms/smb.nes";
  string smb3 = "roms/smb3.nes";
  string ng3 = "roms/ng3.nes";
  string nestest = "roms/nestest.nes";

  cout << "STARTING CART TESTS...\n" << endl;

  // SUPER MARIO BROS.
  cout << "\nSUPER MARIO BROS....\n" << endl;
  CART *cartridge = new CART();
  cartridge->READ_ROM(smb);

  assert(cartridge->PRG_ROM_SIZE == 0x8000);
  assert(cartridge->CHR_ROM_SIZE == 0x2000);
  assert(cartridge->MAPPER_NUMBER == 0x0);
  assert(cartridge->NAMETABLE_MIRRORING == CART::NAMETABLE_MIRRORING::VERTICAL);

  // SUPER MARIO BROS 3.
  cout << "\nSUPER MARIO BROS. 3...\n" << endl;
  cartridge = new CART();
  cartridge->READ_ROM(smb3);

  assert(cartridge->PRG_ROM_SIZE == 0x40000);
  assert(cartridge->CHR_ROM_SIZE == 0x20000);
  assert(cartridge->MAPPER_NUMBER == 0x4);
  assert(cartridge->NAMETABLE_MIRRORING ==
         CART::NAMETABLE_MIRRORING::HORIZONTAL);

  // NINJA GAIDEN
  cout << "\nNINJA GAIDEN 3...\n" << endl;
  cartridge = new CART();
  cartridge->READ_ROM(ng3);

  assert(cartridge->PRG_ROM_SIZE == 0x20000);
  assert(cartridge->CHR_ROM_SIZE == 0x20000);
  assert(cartridge->MAPPER_NUMBER == 0x4);
  // Ninja Gaiden's nametable mirroring is entirely controllered by mapper 4,
  // thus no assert here.

  //===============================
  // FLAG TESTS
  //===============================

  cout << "\nSTARTING CPU TESTS...\n" << endl;

  cout << "\nFLAG TESTS...\n" << endl;
  CPU_6502 *test_cpu = new CPU_6502();

  // INTERRUPT DISABLE

  // For running the test without CMake
  cout << "\nSET INT DISABLE...";
  test_cpu->SET_FLAG(CPU_6502::STATUS_FLAG::INT_DISABLE, true);
  cout << "\nINT DISABLE: " +
              to_string(test_cpu->GET_FLAG(CPU_6502::STATUS_FLAG::INT_DISABLE));

  // Assert
  assert(test_cpu->GET_FLAG(CPU_6502::STATUS_FLAG::INT_DISABLE));

  // For running the test without CMake
  cout << "\nCLEAR INT DISABLE...";
  test_cpu->SET_FLAG(CPU_6502::STATUS_FLAG::INT_DISABLE, false);
  cout << "\nINT DISABLE: " +
              to_string(test_cpu->GET_FLAG(CPU_6502::STATUS_FLAG::INT_DISABLE))
       << endl;

  // Assert
  assert(!test_cpu->GET_FLAG(CPU_6502::STATUS_FLAG::INT_DISABLE));

  // CARRY

  // For running the test without CMake
  cout << "\nSET CARRY...";
  test_cpu->SET_FLAG(CPU_6502::STATUS_FLAG::INT_DISABLE, true);
  cout << "\nCARRY: " +
              to_string(test_cpu->GET_FLAG(CPU_6502::STATUS_FLAG::INT_DISABLE));

  // Assert
  assert(test_cpu->GET_FLAG(CPU_6502::STATUS_FLAG::INT_DISABLE));

  // For running the test without CMake
  cout << "\nCLEAR CARRY...";
  test_cpu->SET_FLAG(CPU_6502::STATUS_FLAG::CARRY, false);
  cout << "\nCARRY: " +
              to_string(test_cpu->GET_FLAG(CPU_6502::STATUS_FLAG::CARRY))
       << endl;

  // Assert
  assert(!test_cpu->GET_FLAG(!CPU_6502::STATUS_FLAG::CARRY));

  // OVERFLOW

  // For running the test without CMake
  cout << "\nSET OVERFLOW...";
  test_cpu->SET_FLAG(CPU_6502::STATUS_FLAG::OVERFLOW, true);
  cout << "\nOVERFLOW: " +
              to_string(test_cpu->GET_FLAG(CPU_6502::STATUS_FLAG::OVERFLOW));

  // Assert
  assert(test_cpu->GET_FLAG(CPU_6502::STATUS_FLAG::OVERFLOW));

  // For running the test without CMake
  cout << "\nCLEAR OVERFLOW...";
  test_cpu->SET_FLAG(CPU_6502::STATUS_FLAG::OVERFLOW, false);
  cout << "\nOVERFLOW: " +
              to_string(test_cpu->GET_FLAG(CPU_6502::STATUS_FLAG::OVERFLOW))
       << endl;

  // Assert
  assert(!test_cpu->GET_FLAG(!CPU_6502::STATUS_FLAG::OVERFLOW));

  // START NESTEST ROM

  cout << "\nNESTEST.NES...\n" << endl;
  cartridge->READ_ROM(nestest);
  test_cpu = new CPU_6502();
  BUS *bus = new BUS();
  PPU_RP2C0X *ppu = new PPU_RP2C0X();

  // Connect hardware
  bus->CONNECT_CART(cartridge);
  cout << "\nROM LOADED" << endl;
  bus->CONNECT_CPU(test_cpu);
  test_cpu->CONNECT_BUS(bus);
  cout << "CPU CONNECTED" << endl;
  bus->CONNECT_PPU(ppu);
  cout << "PPU CONNECTED\n" << endl;

  // Mirror every 16KB. $C000 becomes $0000 and $FFFF becomes $3FFF
  // NOTE: This will be handled properly by a mapper implementation later on,
  // but for now I just want to test the PRG ROM was loaded correctly
  assert(static_cast<int>(bus->READ(0xC000)) ==
         0x4C); // Assert that PRG ROM was loaded correctly. The byte at $C000
  //  should be 0x4C, which is the opcode for JMP with absolute
  //  addresssing.
  cout << "NESTEST STARTING INSTRUCTION CONFIRMED\n" << endl;

  // Set up expected CPU state and clock bus
  bus->CPU->RESET();
  bus->CPU->SP = 0xFD;
  bus->CPU->PC = 0xC000;
  bus->CPU->SET_FLAG(CPU_6502::STATUS_FLAG::INT_DISABLE, true);

  cout << "EXECUTING AUTOMATED TEST SUITE AT PC: C000\n" << endl;

  // Test up to 5000 instructions (about 15000 cycles).
  // NOTE: It only goes to 5000th instructions because after that, nestest
  // begins testing unofficial/illegal opcodes, which are currently
  // implementated in this emulator.
  for (int i = 0; i <= 14575; i++) {

    // 1000th INSTRUCTION
    if (bus->CPU->CURRENT_CPU_STATE.TOTAL_CPU_CYCLES_BEFORE_OP == 2341) {

      assert(bus->CPU->CURRENT_CPU_STATE.A == 0x00);
      assert(bus->CPU->CURRENT_CPU_STATE.X == 0x55);
      assert(bus->CPU->CURRENT_CPU_STATE.Y == 0x69);
      assert(bus->CPU->CURRENT_CPU_STATE.P == 0x67);
      assert(bus->CPU->CURRENT_CPU_STATE.SP == 0xFB);
      assert(bus->CPU->CURRENT_CPU_STATE.PROGRAM_COUNTER == 0xCF2B);
      assert(bus->CPU->CURRENT_OPERATION == 0x30);

      cout << "ACCURATE UP TO 1000 INSTRUCTIONS" << endl;
    }

    // 2000th INSTRUCTION
    if (bus->CPU->CURRENT_CPU_STATE.TOTAL_CPU_CYCLES_BEFORE_OP == 5478) {

      assert(bus->CPU->CURRENT_CPU_STATE.A == 0x3F);
      assert(bus->CPU->CURRENT_CPU_STATE.X == 0x9D);
      assert(bus->CPU->CURRENT_CPU_STATE.Y == 0x40);
      assert(bus->CPU->CURRENT_CPU_STATE.P == 0x65);
      assert(bus->CPU->CURRENT_CPU_STATE.SP == 0xFB);
      assert(bus->CPU->CURRENT_CPU_STATE.PROGRAM_COUNTER == 0xD3E7);
      assert(bus->CPU->CURRENT_OPERATION == 0x20);

      cout << "ACCURATE UP TO 2000 INSTRUCTIONS" << endl;
    }

    // 3000th INSTRUCTION
    if (bus->CPU->CURRENT_CPU_STATE.TOTAL_CPU_CYCLES_BEFORE_OP == 8643) {

      assert(bus->CPU->CURRENT_CPU_STATE.A == 0x00);
      assert(bus->CPU->CURRENT_CPU_STATE.X == 0x55);
      assert(bus->CPU->CURRENT_CPU_STATE.Y == 0xE4);
      assert(bus->CPU->CURRENT_CPU_STATE.P == 0xE5);
      assert(bus->CPU->CURRENT_CPU_STATE.SP == 0xFB);
      assert(bus->CPU->CURRENT_CPU_STATE.PROGRAM_COUNTER == 0xD8C3);
      assert(bus->CPU->CURRENT_OPERATION == 0x10);

      cout << "ACCURATE UP TO 3000 INSTRUCTIONS" << endl;
    }

    // 4000th INSTRUCTION
    if (bus->CPU->CURRENT_CPU_STATE.TOTAL_CPU_CYCLES_BEFORE_OP == 11527) {

      assert(bus->CPU->CURRENT_CPU_STATE.A == 0x00);
      assert(bus->CPU->CURRENT_CPU_STATE.X == 0x78);
      assert(bus->CPU->CURRENT_CPU_STATE.Y == 0x20);
      assert(bus->CPU->CURRENT_CPU_STATE.P == 0x26);
      assert(bus->CPU->CURRENT_CPU_STATE.SP == 0xF9);
      assert(bus->CPU->CURRENT_CPU_STATE.PROGRAM_COUNTER == 0xF973);
      assert(bus->CPU->CURRENT_OPERATION == 0xA9);

      cout << "ACCURATE UP TO 4000 INSTRUCTIONS" << endl;
    }

    // 5000th INSTRUCTION
    if (bus->CPU->CURRENT_CPU_STATE.TOTAL_CPU_CYCLES_BEFORE_OP == 14567) {

      assert(bus->CPU->CURRENT_CPU_STATE.A == 0xFF);
      assert(bus->CPU->CURRENT_CPU_STATE.X == 0x97);
      assert(bus->CPU->CURRENT_CPU_STATE.Y == 0x4E);
      assert(bus->CPU->CURRENT_CPU_STATE.P == 0xA5);
      assert(bus->CPU->CURRENT_CPU_STATE.SP == 0xF9);
      assert(bus->CPU->CURRENT_CPU_STATE.PROGRAM_COUNTER == 0xC6B2);
      assert(bus->CPU->CURRENT_OPERATION == 0x48);

      cout << "ACCURATE UP TO 5000 INSTRUCTIONS" << endl;
    }

    bus->CLOCK();
  }
  cout << "\nDONE" << endl;

  return 0;
}
