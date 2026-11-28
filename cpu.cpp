// cpu.cpp - Steps 7 and 8: fetch, decode, execute.
// The calculations use the gate-based parts (adder, mux, decoder).
// Normal C++ is only used for loops, array indexes and printing.

#include <iostream>
#include <string>
#include "cpu.h"
#include "gates.h"
#include "arith.h"
#include "mux.h"
#include "decoder.h"
#include "registers.h"
#include "loader.h"
using namespace std;

const int MAX_STEPS = 10000; // stop if the CPU runs this many instructions

// Turns the first "count" bits of an array into a normal number (for printing
// and for choosing a memory address).
// In: the bits (index 0 is the smallest bit) and how many bits to use.
// Out: the number.
int bitsToInt(const int bits[16], int count) {
    int value = 0;
    int weight = 1;
    for (int i = 0; i < count; i++) {
        value = value + bits[i] * weight;
        weight = weight * 2;
    }
    return value;
}

// Turns 16 bits into a signed number (two's complement) for printing.
// In: the 16 bits. Out: a number from -32768 to 32767.
int toSigned(const int bits[16]) {
    int value = bitsToInt(bits, 16);
    if (bits[15] == 1)
        value = value - 65536;
    return value;
}

// Prints the IR in groups: opcode, dest, src1, src2, and the last 8 bits.
// In: the 16 bits of the IR. Out: text on the screen (biggest bit first).
void printIR(const int ir[16]) {
    for (int i = 15; i >= 0; i--) {
        cout << ir[i];
        if (i >= 8) {
            if (i % 2 == 0)
                cout << " ";
        }
    }
}

// Prints the values of R0 to R3 (as signed numbers) on one line.
// In: the register file. Out: text on the screen.
void printRegisters(const RegFile &rf) {
    for (int i = 0; i < 4; i++) {
        int value[16];
        readRegFile(rf, i / 2, i % 2, value);
        cout << "  R" << i << " = " << toSigned(value);
    }
    cout << "\n";
}

// Runs the program that is in memory, one instruction at a time,
// until HALT (or until MAX_STEPS instructions).
// In: nothing (the program is in memory). Out: text on the screen.
void runCpu() {
    Reg16 PC;
    Reg16 IR;
    RegFile RF;
    initReg16(PC);
    initReg16(IR);
    initRegFile(RF);

    int zero[16] = {0};
    int count = 0;

    while (true) {
        if (count == MAX_STEPS) {
            cout << "Stopped: " << MAX_STEPS << " instructions were run without a HALT.\n";
            return;
        }
        count++;

        // ---------------- FETCH ----------------
        int pc[16];
        readReg16(PC, pc);
        int address = bitsToInt(pc, 8);

        cout << "Instruction " << count << ": " << programText[address] << "\n";

        int instruction[16];
        readMemory(address, instruction);   // 1. read the instruction at PC

        int pcNext[16];
        adder16(pc, zero, 1, pcNext);       // 2. PC + 1

        clockReg16(IR, instruction, 1, 0);  // 3. clock tick: IR and PC save
        clockReg16(IR, instruction, 1, 1);
        clockReg16(PC, pcNext, 1, 0);
        clockReg16(PC, pcNext, 1, 1);

        int ir[16];
        readReg16(IR, ir);

        cout << "  FETCH PC = " << address << ", IR = ";
        printIR(ir);
        cout << ", PC is now " << bitsToInt(pcNext, 16) << "\n";

        // ---------------- DECODE ----------------
        int op[4];
        decoder2to4(ir[15], ir[14], 1, op);
        int isLOAD = op[0];
        int isADD = op[1];
        int isSUB = op[2];
        int isHALT = op[3];

        int src1[16];
        int src2[16];
        readRegFile(RF, ir[11], ir[10], src1);
        readRegFile(RF, ir[9], ir[8], src2);

        int dest = ir[13] * 2 + ir[12];
        int reg1 = ir[11] * 2 + ir[10];
        int reg2 = ir[9] * 2 + ir[8];

        cout << "  DECODE opcode " << ir[15] << ir[14] << " = ";
        if (isLOAD == 1) {
            cout << "LOAD, dest = R" << dest << ", number = " << bitsToInt(ir, 12);
        } else if (isHALT == 1) {
            cout << "HALT";
        } else {
            if (isADD == 1)
                cout << "ADD";
            else
                cout << "SUB";
            cout << ", dest = R" << dest
                 << ", src1 = R" << reg1 << " (" << toSigned(src1) << ")"
                 << ", src2 = R" << reg2 << " (" << toSigned(src2) << ")";
        }
        cout << "\n";

        // ---------------- EXECUTE ----------------
        // First work out everything (like real hardware), then tick the clock.
        int number[16];
        for (int i = 0; i < 12; i++)
            number[i] = ir[i];
        for (int i = 12; i < 16; i++)
            number[i] = 0;

        int notB[16];
        for (int i = 0; i < 16; i++)
            notB[i] = gateNOT(src2[i]);

        int bInput[16];
        mux2_16(isSUB, src2, notB, bInput);  // ADD uses src2, SUB uses NOT src2

        int result[16];
        adder16(src1, bInput, isSUB, result); // isSUB is the "+ 1" for SUB

        int writeData[16];
        mux2_16(isLOAD, result, number, writeData); // LOAD writes the number

        int regWrite = gateNOT(isHALT);      // every instruction except HALT writes

        if (isHALT == 1) {
            cout << "  EXECUTE stop\n";
            break;
        }

        // clock tick: save the answer into the destination register
        writeRegFile(RF, ir[13], ir[12], regWrite, writeData, 0);
        writeRegFile(RF, ir[13], ir[12], regWrite, writeData, 1);

        // read the register back to show what was really saved
        int saved[16];
        readRegFile(RF, ir[13], ir[12], saved);

        cout << "  EXECUTE R" << dest << " = ";
        if (isLOAD == 1) {
            cout << toSigned(saved);
        } else if (isADD == 1) {
            cout << toSigned(src1) << " + " << toSigned(src2) << " = " << toSigned(saved);
        } else {
            cout << toSigned(src1) << " - " << toSigned(src2) << " = " << toSigned(saved);
        }
        cout << "\n";

        printRegisters(RF);
    }

    cout << "Finished.\n";
    printRegisters(RF);
}