// registers.cpp - Step 5: the 16-bit register and the register file (R0 to R3).

#include "registers.h"
#include "mux.h"
#include "decoder.h"

// Sets all 16 flip-flops of a register to 0.
// In: the register. Out: the register is changed (all bits 0).
void initReg16(Reg16 &r) {
    for (int i = 0; i < 16; i++)
        initDFF(r.bit[i]);
}

// Copies the 16 stored bits of a register into out[].
// In: the register. Out: out[0..15] (index 0 is the smallest bit).
void readReg16(const Reg16 &r, int out[16]) {
    for (int i = 0; i < 16; i++)
        out[i] = r.bit[i].q;
}

// Gives one clock value to a 16-bit register.
// In: the register, new data d[], write enable we, and the clock clk.
// Out: the register is changed. Each flip-flop gets mux2(we, oldBit, d[i]),
// so with we = 0 the register keeps its old value.
void clockReg16(Reg16 &r, const int d[16], int we, int clk) {
    for (int i = 0; i < 16; i++) {
        int input = mux2(we, r.bit[i].q, d[i]);
        clockDFF(r.bit[i], input, clk);
    }
}

// Sets all four registers of the register file to 0.
// In: the register file. Out: the register file is changed.
void initRegFile(RegFile &rf) {
    for (int i = 0; i < 4; i++)
        initReg16(rf.r[i]);
}

// Writes data into one register of the register file.
// In: the register number (d1 d0), write enable we, data[] and the clock clk.
// Out: the register file is changed (only the chosen register, or none).
// The decoder makes one write-enable line for each register.
void writeRegFile(RegFile &rf, int d1, int d0, int we, const int data[16], int clk) {
    int lines[4];
    decoder2to4(d1, d0, we, lines);
    for (int i = 0; i < 4; i++)
        clockReg16(rf.r[i], data, lines[i], clk);
}

// Reads one register of the register file.
// In: the register number (s1 s0). Out: out[] gets its 16 bits.
// A 4-way mux chooses which register value comes through.
void readRegFile(const RegFile &rf, int s1, int s0, int out[16]) {
    int v0[16];
    int v1[16];
    int v2[16];
    int v3[16];
    readReg16(rf.r[0], v0);
    readReg16(rf.r[1], v1);
    readReg16(rf.r[2], v2);
    readReg16(rf.r[3], v3);
    mux4_16(s1, s0, v0, v1, v2, v3, out);
}