#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <ios>
#include <iostream>
#include <sstream>
#include <string>
#include <sys/types.h>

// this project
#include "../../ui/state.h"
#include "../../ui/views/main_screen/bottom_row/submenus/log/log_component.h"
#include "CART.h"

// TODO:: FINISH COMMENTS

using namespace std;
using namespace UIState;      // I18nObject
using namespace LogComponent; // AddLogEntry

//==========================
//
// This class represents a NES cart. Currently supports archaic iNES, iNES, and
// NES 2.0.
//
// Current flow: READ_ROM calls READ_HEADER, READ_HEADER then calls
// READ_ROM_SIZE_INES then READ_FLAGS_INES if iNES or archaic iNES, or
// READ_HEADER_NES_2 if NES 2.0. After the header is run the PRG and CHR ROM
// sizes should be initialized, READ_ROM resumes execution and PRG ROM, CHR ROM,
// and the trainer data (if present) are read into their respective containers.
//
//
// As some flags are not commonly supported by emulators, not everything will be
// implemented at first, only the necessary functions.
//
// On mappers: since in real life the NES cart contains the mapper chip, in this
// implemtation the cart owns the mapper. When the CPU or PPU reads/writes
// to/from and address, first the read/write function for the cart (defined in
// this file) is called, the read/write function then calls the read/write
// function of the mapper. If the address recieved from the PPU/CPU falls into
// the mapper address range, then the mapper handles it and 0 is returned to the
// call site in the bus. If it falls outside of the mapper's address range, then
// -1 is returned and the address falls into another range and is handled
// appropriately in the BUS's read/write functions.
//
//
//
//
// NOTE: In this file when I say "5th bit" or "2nd bit", I am NOT starting
// from index 0. For example, with 0000 0100 I would say the "3rd" bit is set.
// However my commments in CPU/OPERATIONS.cpp do go off index 0 (reason: I
// implemented the operations while looking at/using nesdevwiki as a reference,
// which goes off index 0).
//==========================

//==========================
//  HELPER FUNCTIONS
//==========================

// Combines read flag and read rom helper functions, parses and loads ROM
// metadata.
int CART::READ_HEADER() {

  // Verify that tht first 4 bytes equal "NES<EOF>"
  array<uint8_t, 4> nes_confirm;
  copy(HEADER_BUFFER.begin(), HEADER_BUFFER.begin() + 4, nes_confirm.begin());
  if (CHECK_HEADER(nes_confirm) != 0) {
    AddLogEntry(I18nObject.tr("FAILED_HEADER_CHECK"));
    return -1;
  }

  // Set flag bytes
  FLAGS_6 = HEADER_BUFFER[6];
  FLAGS_7 = HEADER_BUFFER[7];
  FLAGS_8 = HEADER_BUFFER[8];
  FLAGS_9 = HEADER_BUFFER[9];
  FLAGS_10 = HEADER_BUFFER[10];

  FLAGS_11 = HEADER_BUFFER[11];
  FLAGS_12 = HEADER_BUFFER[12];
  FLAGS_13 = HEADER_BUFFER[13];
  FLAGS_14 = HEADER_BUFFER[14];
  FLAGS_15 = HEADER_BUFFER[15];
  // iNES 1.0
  if (CART_VERSION == CART_VERSION::INES) {

    // Get size of CHR ROM, PRG ROM, and determine whether CHR RAM is used
    if (READ_ROM_SIZE_INES() != 0) {
      AddLogEntry(I18nObject.tr("FAILED_READING_ROM_SIZE"));
      return -1;
    }

    // Load flags
    if (READ_FLAGS_INES() != 0) {
      AddLogEntry(I18nObject.tr("FAILED_READING_FLAGS"));
      return -1;
    }

    return 0;
  }
  // iNES 2.0
  else if (CART_VERSION == CART_VERSION::NES_2) {

    // Read entire NES 2.0 header. Since bytes 4 and 5 only store the LSB (Least
    // Significant Bits) of the CHR and PRG rom sizes, I think its better not to
    // make a separate function to read the rom size.
    if (READ_HEADER_NES_2() != 0) {
      AddLogEntry(I18nObject.tr("FAILED_READING_HEADER"));
      return -1;
    }

    return 0;
  }

  return 0;
}

// iNES 2.0
int CART::READ_HEADER_NES_2() {

  // Read PRG and CHR rom size LSB from bytes 4 and 5
  uint8_t prg_rom_size_lsb = HEADER_BUFFER[4];
  uint8_t chr_rom_size_lsb = HEADER_BUFFER[5];

  // FLAGS 6

  // Parse nametable arrangement, horizontal arrangement means vertical
  // mirroring and vice-versa
  NAMETABLE_MIRRORING = (FLAGS_6 & 0x1);
  if (NAMETABLE_MIRRORING == NAMETABLE_MIRRORING::HORIZONTAL) {
    AddLogEntry(I18nObject.tr("NAMETABLE_MIRRORING:_HORIZONTAL"));
  } else if (NAMETABLE_MIRRORING == NAMETABLE_MIRRORING::VERTICAL) {
    AddLogEntry(I18nObject.tr("NAMETABLE_MIRRORING:_VERTICAL"));
  }

  // Determine if persistent saving is used (ex. battery-backed RAM) (if 2nd
  // bit is set)
  PRG_RAM_PRESENT = (FLAGS_6 & 0x2);
  AddLogEntry(I18nObject.tr("PRG_RAM_PRESENT:_") + to_string(PRG_RAM_PRESENT));

  // Determine if trainer is present (if 3rd bit is set)
  TRAINER_PRESENT = (FLAGS_6 & 0x4);
  AddLogEntry(I18nObject.tr("TRAINER_PRESENT:_") + to_string(TRAINER_PRESENT));

  // Determine if an alternative nametable layout is used (if 4th bit is set)
  ALTERNATE_NAMETABLE_LAYOUT = (FLAGS_6 & 0x8);
  AddLogEntry(I18nObject.tr("ALTERNATE_NAMETABLE_LAYOUT:_") +
              to_string(ALTERNATE_NAMETABLE_LAYOUT));

  // Get lower 4 bits of mapper number (mask last for bits then left shift 4)
  uint8_t mapper_lower_4_bits = (FLAGS_6 & 0xF0) >> 4;

  // FLAGS 7

  // Decides console type
  if ((FLAGS_7 & 0x03) == 0x00) {
    CONSOLE_TYPE = CONSOLE_TYPE::STANDARD_NES;
  } else if ((FLAGS_7 & 0x01) == 0x01) {
    CONSOLE_TYPE = CONSOLE_TYPE::VS_SYSTEM;
  } else if ((FLAGS_7 & 0x02) == 0x02) {
    CONSOLE_TYPE = CONSOLE_TYPE::PC10;
  } else if ((FLAGS_7 & 0x03) == 0x03) {
    CONSOLE_TYPE = CONSOLE_TYPE::EXTENDED_CONSOLE_TYPE;
  }

  AddLogEntry(I18nObject.tr("CONSOLE_TYPE:_") + to_string(CONSOLE_TYPE));

  // Get middle 4 bits of mapper number (mask last for bits then left shift 4),
  // in iNES 1.0 this would be the upper 4 bits of the mapper number, but mapper
  // numbers in NES 2.0 are 12 bits, there is also a 4 bit submapper number
  uint8_t mapper_middle_4_bits = (FLAGS_7 & 0xF0) >> 4;

  // FLAGS 8

  // Get most sig bits of mapper number
  uint8_t mapper_upper_4_bits = (FLAGS_8 & 0x0F);

  // Get final mapper
  MAPPER_NUMBER = ((mapper_upper_4_bits << 8) | (mapper_middle_4_bits << 4)) |
                  mapper_lower_4_bits;
  // Get submapper number, see comment in cart.h on what a submapper is
  SUBMAPPER_NUMBER = (FLAGS_8 & 0xF0) >> 4;

  AddLogEntry(I18nObject.tr("MAPPER_NUMBER:_") + to_string(MAPPER_NUMBER));
  AddLogEntry(I18nObject.tr("SUBMAPPER_NUMBER:_") +
              to_string(SUBMAPPER_NUMBER));

  // FLAGS 9, if the size msb is 0xF (1111), the exponent multiplier notation is
  // used to calculate the size.

  uint8_t prg_rom_size_msb = (FLAGS_9 & 0x0F);
  uint8_t chr_rom_size_msb = (FLAGS_9 & 0xF0) >> 4;

  // Get final PRG ROM size
  if (prg_rom_size_msb == 0x0F) { // exponent multiplier notation

    uint8_t exponent = (prg_rom_size_lsb & 0xFC) >>
                       2; // FC masks the most sig 6 bits (1111 11xx)
    uint8_t multiplier = (prg_rom_size_lsb & 0x03); // Get first 2 bits

    // Formula is 2^exponent * (multiplier * 2 + 1)
    PRG_ROM_SIZE =
        static_cast<uint8_t>((pow(2, exponent))) * ((multiplier * 2) + 1);

    PRG_ROM.resize(PRG_ROM_SIZE); // resize backing vector

  } else { // if not 0xF, calculate normally

    PRG_ROM_SIZE = (prg_rom_size_msb << 8) | (prg_rom_size_lsb);
    PRG_ROM_SIZE = PRG_ROM_SIZE * 0x4000; // Multiply by 16kb
    PRG_ROM.resize(PRG_ROM_SIZE);         // Resize backing vector
  }

  // Get final CHR ROM size
  if (chr_rom_size_msb == 0x0F) { // exponent multiplier notation

    uint8_t exponent = (chr_rom_size_lsb & 0xFC) >>
                       2; // FC masks the most sig 6 bits (1111 11xx)
    uint8_t multiplier = (chr_rom_size_lsb & 0x03); // Get first 2 bits

    // Formula is 2^exponent * (multiplier * 2 + 1)
    CHR_ROM_SIZE =
        static_cast<uint8_t>((pow(2, exponent))) * ((multiplier * 2) + 1);
    CHR_ROM.resize(CHR_ROM_SIZE); // resize backing vector

  } else { // if not 0xF, calculate normally

    CHR_ROM_SIZE = (chr_rom_size_msb << 8) | (chr_rom_size_lsb);
    CHR_ROM_SIZE = CHR_ROM_SIZE * 0x2000; // Multiply by 8kb
    CHR_ROM.resize(CHR_ROM_SIZE);         // resize backing vector
  }

  // Actual value are stored as amount of bytes, but for readability divide by
  // 1KB (0x400)
  AddLogEntry(I18nObject.tr("PRG_ROM_SIZE:_") +
              to_string(PRG_ROM_SIZE / 0x400) + "KB");
  AddLogEntry(I18nObject.tr("CHR_ROM_SIZE:_") +
              to_string(CHR_ROM_SIZE / 0x400) + "KB");

  // FLAGS 10

  uint8_t prg_ram_size_shift_count = (FLAGS_10 & 0x0F);
  uint8_t eeprom_size_shift_count = ((FLAGS_10 & 0xF0) >> 4);

  if (prg_ram_size_shift_count == 0x00) {
    PRG_RAM_PRESENT = false;
  } else { // if shift count is not 0, 64 << shift value
    PRG_RAM_PRESENT = true;
    PRG_RAM_SIZE = 0x40 << prg_ram_size_shift_count;
    PRG_RAM.resize(PRG_RAM_SIZE); // resize backing vector
    AddLogEntry(I18nObject.tr("PRG_RAM_SIZE:_") +
                to_string(PRG_RAM_SIZE / 0x400) + "KB");
  }
  if (eeprom_size_shift_count == 0x00) {
    EEPROM_PRESENT = false;
  } else {
    EEPROM_PRESENT = true;
    EEPROM_SIZE = 0x40 << eeprom_size_shift_count;
    AddLogEntry(I18nObject.tr("EEPROM_SIZE:_") +
                to_string(EEPROM_SIZE / 0x400) + "KB");
  }

  // FLAGS 11

  uint8_t chr_ram_size_shift_count = (FLAGS_11 & 0x0F);
  uint8_t chr_nvram_size_shift_count = ((FLAGS_11 & 0xF0) >> 4);

  if (chr_ram_size_shift_count == 0x00) {
    USES_CHR_RAM = false;
  } else { // if shift count is not 0, 64 << shift value
    USES_CHR_RAM = true;
    CHR_RAM_SIZE = 0x40 << chr_ram_size_shift_count;
    CHR_RAM.resize(CHR_RAM_SIZE); // resize backing vector
    AddLogEntry(I18nObject.tr("CHR_RAM_SIZE:_") +
                to_string(CHR_RAM_SIZE / 0x400) + "KB");
  }
  if (chr_nvram_size_shift_count == 0x00) {
    CHR_NVRAM_PRESENT = false;
  } else {
    CHR_NVRAM_PRESENT = true;
    CHR_NVRAM_SIZE = 0x40 << chr_nvram_size_shift_count;
    AddLogEntry(I18nObject.tr("CHR_NVRAM_SIZE:_") +
                to_string(CHR_NVRAM_SIZE / 0x400) + "KB");
  }

  // FLAGS 12

  CPU_PPU_TIMING = (FLAGS_12 & 0x3);

  // FLAGS 13
  if (CONSOLE_TYPE == CONSOLE_TYPE::VS_SYSTEM) {
    VS_PPU_TYPE = (FLAGS_13 & 0x0F);
    VS_HARDWARE_TYPE = (FLAGS_13 & 0xF0) >> 4;
  } else if (CONSOLE_TYPE == CONSOLE_TYPE::EXTENDED_CONSOLE_TYPE) {
    EXT_SYS_TYPE = (FLAGS_13 & 0x0F);
  }

  // FLAGS 14
  MISC_ROMS = FLAGS_15;

  // FLAGS 15
  DEFAULT_EXPANSION_DEVICE = FLAGS_15;

  return 0;
}

// Read flag bytes and set values for iNES 1.0
int CART::READ_FLAGS_INES() {

  // FLAGS 6

  // Parse nametable arrangement, horizontal arrangement means vertical
  // mirroring and vice-versa
  NAMETABLE_MIRRORING = (FLAGS_6 & 0x1);
  if (NAMETABLE_MIRRORING == NAMETABLE_MIRRORING::HORIZONTAL) {
    AddLogEntry(I18nObject.tr("NAMETABLE_MIRRORING:_HORIZONTAL"));
  } else if (NAMETABLE_MIRRORING == NAMETABLE_MIRRORING::VERTICAL) {
    AddLogEntry(I18nObject.tr("NAMETABLE_MIRRORING:_VERTICAL"));
  }

  // Determine if persistent saving is used (ex. battery-backed SRAM) (if 2nd
  // bit is set)
  PRG_RAM_PRESENT = (FLAGS_6 & 0x2);
  AddLogEntry(I18nObject.tr("PRG_RAM_PRESENT:_") + to_string(PRG_RAM_PRESENT));

  // Determine if trainer is present (if 3rd bit is set)
  TRAINER_PRESENT = (FLAGS_6 & 0x4);
  AddLogEntry(I18nObject.tr("TRAINER_PRESENT:_") + to_string(TRAINER_PRESENT));

  // Determine if an alternative nametable layout is used (if 4th bit is set)
  ALTERNATE_NAMETABLE_LAYOUT = (FLAGS_6 & 0x8);
  AddLogEntry(I18nObject.tr("ALTERNATE_NAMETABLE_LAYOUT:_") +
              to_string(ALTERNATE_NAMETABLE_LAYOUT));

  // Get lower 4 bits of mapper number (mask last for bits then left shift 4)
  uint8_t mapper_lower_4_bits = (FLAGS_6 & 0xF0) >> 4;

  // FLAGS 7

  if (CART_VERSION !=
      CART_VERSION::ARCH_INES) { // bytes 7-15 are unused in archaic iNES

    // Does the rom use the VS unisystem (I dont even know what the hell that
    // is, right now I'm basing my implemtation off iNES format page on nesdev
    // wiki and saw vs system. Maybe I'll implement it down the line if I'm
    // bored and I want to make this emulator more accurate)
    if ((FLAGS_7 & 0x01) == 0x01) {
      CONSOLE_TYPE = CONSOLE_TYPE::VS_SYSTEM;
    }
    // Same as above, apparently PC10 was some arcade thing I guess?
    else if ((FLAGS_7 & 0x02) == 0x02) {
      CONSOLE_TYPE = CONSOLE_TYPE::PC10;
    } else if ((FLAGS_7 & 0x03) == 0x00) {
      CONSOLE_TYPE = CONSOLE_TYPE::STANDARD_NES;
    }

    // Get upper 4 bits of mapper number (mask last for bits then left shift 4)
    uint8_t mapper_upper_4_bits = (FLAGS_7 & 0xF0) >> 4;

    // Get final mapper number
    MAPPER_NUMBER = (mapper_upper_4_bits << 4) | mapper_lower_4_bits;
    AddLogEntry(I18nObject.tr("MAPPER_NUMBER:_") + to_string(MAPPER_NUMBER));

    // FLAGS 8 - flags 8 byte just contains the PRG RAM size, although in
    // iNES 1.0 this is not considered reliable. I'm setting it this way for now
    // and will change is once iNES 2.0 is supported

    if (FLAGS_8 == 0) { // for compatibility purposes, a value of 0 infers 8KB
      PRG_RAM_SIZE = 0x2000;
    } else { // like CHR ROM size, it is in 8KB units, so multiply by 0x2000
      PRG_RAM_SIZE = FLAGS_8 * 0x2000;
    }
    AddLogEntry(I18nObject.tr("PRG_RAM_SIZE:_") +
                to_string(PRG_RAM_SIZE / 0x400) + "KB");

    // FLAGS 9 - TV system, although official it is almost never used
    TV_SYSTEM = (FLAGS_9 & 0x01);

    // FLAGS 10
    // NOTE: The first 2 bits of the flag 10 byte actually also denote the TV
    // system, but since the flag 10 byte isn't even official and I already set
    // is using the flag 9 byte (not that that byte is commonly used anyway...),
    // I'm deciding to not parse the TV system value again
    PRG_RAM_PRESENT = (FLAGS_10 & 0x10); // if 5th bit is set
    BUS_CONFLICTS =
        (FLAGS_10 & 0x20); // if 6th bit is set (nesdev wiki barely says
                           // anything about this, but fuck it we ball)

    return 0;
  } else {
    MAPPER_NUMBER = mapper_lower_4_bits;
    AddLogEntry(I18nObject.tr("MAPPER_NUMBER:_") + to_string(MAPPER_NUMBER));
  }
  return 0;
}

// Load ROM sizes from bytes 4 and 5
int CART::READ_ROM_SIZE_INES() {

  // Get PRG ROM size value (byte 4) and multiply it by 16kb (0x4000)
  PRG_ROM_SIZE = HEADER_BUFFER[4] * 0x4000;

  // Get CHR ROM size value (byte 5) and multiply it by 8kb (0x2000)
  // If value of byte 5 is 0, then the rom uses CHR RAM instead
  if (HEADER_BUFFER[5] != 0) {
    CHR_ROM_SIZE = HEADER_BUFFER[5] * 0x2000;
  } else {
    CHR_ROM_SIZE = HEADER_BUFFER[5];
    USES_CHR_RAM = true;
  }

  // Actual value are stored as amount of bytes, but for readability divide by
  // 1KB (0x400)
  AddLogEntry(I18nObject.tr("PRG_ROM_SIZE:_") +
              to_string(PRG_ROM_SIZE / 0x400) + "KB");

  AddLogEntry(I18nObject.tr("CHR_ROM_SIZE:_") +
              to_string(CHR_ROM_SIZE / 0x400) + "KB");

  return 0;
}

// Attempts to load rom using provided file name
int CART::READ_ROM(string file_name) {

  // Load file and check if file is over 16 bytes
  ifstream rom_file(file_name, ios::binary);
  if (!rom_file) {
    AddLogEntry(I18nObject.tr("UNABLE_TO_READ_ROM"));
    return -1;
  }

  // reinterpret_cast allows any pointer to be converted into any other
  // pointer type, ifstream .read takes in char* and streamsize, so
  // header_buffer is casted to char*
  if (!rom_file.read(reinterpret_cast<char *>(HEADER_BUFFER.data()),
                     HEADER_BUFFER.size())) {
    AddLogEntry(I18nObject.tr("UNABLE_TO_READ_ROM"));
    return -1;
  }

  // Add bytes 12 - 15 together (this is for determining iNES format
  // version)
  array<uint8_t, 4> byte_confirm;
  uint16_t byte_total = 0;
  copy(HEADER_BUFFER.begin() + 12,
       HEADER_BUFFER.begin() +
           16, // the index pointed to by the second arg of copy() is NOT
               // included in the copy, so this copies the data in indicies 12,
               // 13, 14, and 15, but not 16
       byte_confirm.begin());
  for (uint8_t byte : byte_confirm) {
    byte_total += byte;
  }

  // iNES format version (if 3rd bit not set and 4th bit set (value of 2),
  // then iNES 2.0)
  uint8_t flags_7 = HEADER_BUFFER[7];

  if ((flags_7 & 0x0C) == 0x08) {
    CART_VERSION = CART_VERSION::NES_2;
    AddLogEntry(I18nObject.tr("CART_VERSION:_") + "NES 2.0");
  }
  // If 3rd bit set bit set and 4th not set (value of 1), the archaic iNES
  else if ((flags_7 & 0x0C) == 0x04) {
    CART_VERSION = CART_VERSION::ARCH_INES;
    AddLogEntry(I18nObject.tr("CART_VERSION:_") + "ARCHAIC INES");
  }
  // If both 3rd and 4th bits are unset AND bytes 12-15 are 0, then iNES
  else if (((flags_7 & 0x0C) == 0x00) && byte_total == 0) {
    CART_VERSION = CART_VERSION::INES;
    AddLogEntry(I18nObject.tr("CART_VERSION:_") + "INES 1.0");
  }
  // else, archaic iNES
  else {
    CART_VERSION = CART_VERSION::ARCH_INES;
    AddLogEntry(I18nObject.tr("CART_VERSION:_") + "ARCHAIC INES");
  }

  // Read all values from header
  if (READ_HEADER() != 0) {
    AddLogEntry(I18nObject.tr("UNABLE_TO_READ_HEADER"));
    return -1;
  }

  // Load trainer data if available (next 512 bytes)
  if (TRAINER_PRESENT) {
    if (!rom_file.read(reinterpret_cast<char *>(TRAINER.data()),
                       TRAINER.size())) {
      AddLogEntry(I18nObject.tr("UNABLE_TO_READ_TRAINER"));
      return -1;
    }
    AddLogEntry(I18nObject.tr("PRG_ROM_LOADED"));
  }

  // Load PRG ROM
  if (!rom_file.read(reinterpret_cast<char *>(PRG_ROM.data()), PRG_ROM_SIZE)) {
    AddLogEntry(I18nObject.tr("UNABLE_TO_READ_PRG_ROM"));
    return -1;
  }
  AddLogEntry(I18nObject.tr("PRG_ROM_LOADED"));

  // Load CHR ROM (if present)
  if (!USES_CHR_RAM) {
    // Load CHR ROM
    if (!rom_file.read(reinterpret_cast<char *>(CHR_ROM.data()),
                       CHR_ROM_SIZE)) {
      AddLogEntry(I18nObject.tr("UNABLE_TO_READ_CHR_ROM"));
      return -1;
    }
    AddLogEntry(I18nObject.tr("CHR_ROM_LOADED"));
  }

  // Set mapper

  // Get the amount of banks/ 16KB/8KB units for PRG/CHR ROM
  uint8_t prg_rom_units = PRG_ROM_SIZE / 0x4000;
  uint8_t chr_rom_units = CHR_ROM_SIZE / 0x2000;

  switch (MAPPER_NUMBER) {

  case 0x00: {
    MAPPER_CHIP = new MAPPER_0(prg_rom_units, chr_rom_units, USES_CHR_RAM);
    break;
  }
  }

  return 0;
}

// Verifies if the ROM is valid by check the first 4 bytes of the header, the
// first 4 bytes should be equal to "NES<EOF>"
int CART::CHECK_HEADER(array<uint8_t, 4> bytes) {

  // NES<EOF>
  array<uint8_t, 4> good_header = {0x4E, 0x45, 0x53, 0x1A};

  // If the first for bytes equal the canonical NES header above
  if (good_header == bytes) {

    // Convert first 4 bytes to string
    stringstream byte_stringstream;
    for (streamsize i = 0; i < 4; ++i) {
      byte_stringstream << format("{:02x} ", bytes[i]);
    }
    string byte_string = byte_stringstream.str();

    AddLogEntry(I18nObject.tr("ROM_CONFIRMED:_") + byte_string);
    return 0;
  } else {
    return -1;
  }
}

// Passes address recieved from the cpu to the mapper read function.
int CART::CART_CPU_READ(uint16_t addr, uint8_t &data) {

  // Pass mapped address as ref
  uint32_t mapped_addr;

  // Attempt mapper read and get return value
  int mapper_return = MAPPER_CHIP->MAPPER_CPU_READ(addr, mapped_addr, data);

  // 0 or 1 means the address fell into the addressable range
  if (mapper_return == 0 || mapper_return == 1) {

    // In some situations the mapper can directly set the data value
    // (represented in this emulator by a return value of 1), so we just return.
    if (mapper_return == 1) {
      return 0;
    } else {
      data = PRG_ROM[mapped_addr];
      return 0;
    }
  }
  return -1;
}

// Write data the address from the CPU matches the range for PRG ROM/CHR
// ROM/RAM
int CART::CART_CPU_WRITE(uint16_t addr, uint8_t data) {

  // Pass mapped address as ref
  uint32_t mapped_addr;

  // Attempt mapper read and get return value
  int mapper_return = MAPPER_CHIP->MAPPER_CPU_READ(addr, mapped_addr, data);

  // In some situations the mapper can directly set the data value
  // (represented in this emulator by a return value of 1), so we just return.
  if (mapper_return == 0 | mapper_return == 1) {

    if (mapper_return == 1) {
      return 0;
    } else {
      PRG_ROM[mapped_addr] = data;
      return 0;
    }
  }
  return -1;
}

// Read data the address from the PPU matches the range for PRG ROM/CHR
// ROM/RAM
int CART::CART_PPU_READ(uint16_t addr, uint8_t &data) {

  // Pass mapped address as ref
  uint32_t mapped_addr;
  if (MAPPER_CHIP->MAPPER_PPU_READ(addr, mapped_addr)) {
    data = CHR_ROM[mapped_addr];
    return 0;
  }

  return -1;
}

// Write data the address from the PPU matches the range for PRG ROM/CHR
// ROM/RAM
int CART::CART_PPU_WRITE(uint16_t addr, uint8_t data) {

  // Pass mapped address as ref
  uint32_t mapped_addr;
  if (MAPPER_CHIP->MAPPER_PPU_READ(addr, mapped_addr)) {
    CHR_ROM[mapped_addr] = data;
    return 0;
  }

  return -1;
}
