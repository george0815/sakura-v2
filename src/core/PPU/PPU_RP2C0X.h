// Nothing for now, just a stub so the bus has something to connect to.

class PPU_RP2C0X {

public:
  //==========================
  // REGISTERS - PPU registers, each register is implemented as a bit-packing
  // union/register overlay (bitfield struct inside a union) to allow accessing
  // it as a raw integer, or modifying a specific bit.
  //==========================

  void CLOCK() { return; }
};
