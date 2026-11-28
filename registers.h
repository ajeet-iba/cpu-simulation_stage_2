#ifndef REGISTERS_H
#define REGISTERS_H

#include "flipflop.h"

struct Reg16 { DFF bit[16]; };
struct RegFile { Reg16 r[4]; };

void initReg16(Reg16 &r);
void readReg16(const Reg16 &r, int out[16]);
void clockReg16(Reg16 &r, const int d[16], int we, int clk);

void initRegFile(RegFile &rf);
void writeRegFile(RegFile &rf, int d1, int d0, int we, const int data[16], int clk);
void readRegFile(const RegFile &rf, int s1, int s0, int out[16]);

#endif