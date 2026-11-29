#include "BUS.h"
#include <iostream>

//==========================
//
//
//
//
//
//
//
//==========================

using namespace std;

void BUS::CONNECT_CART(CART *cart) {
  PRG_ROM = &cart->PRG_ROM;
  cout << "\nPRG ROM LOADED\n" << endl;
}

void BUS::CONNECT_CPU(CPU_6502 *cpu) {
  CPU = cpu;
  cout << "\nCPU CONNECTED\n" << endl;
}

void BUS::CONNECT_PPU(PPU_RP2C0X *ppu) {
  PPU = ppu;
  cout << "\nPPU CONNECTED\n" << endl;
}
