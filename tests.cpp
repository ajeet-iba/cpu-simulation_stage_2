// tests.cpp - small tests for Steps 1 to 5.
// Run them with:  ./cpu --test

#include <iostream>
#include "tests.h"
#include "gates.h"
#include "arith.h"
#include "mux.h"
#include "decoder.h"
#include "flipflop.h"
#include "registers.h"
#include "cpu.h"
using namespace std;

// Prints 16 bits, biggest bit first, then a new line.
// In: the 16 bits. Out: text on the screen.
void print16(const int x[16]) {
    for (int i = 15; i >= 0; i--)
        cout << x[i];
    cout << "\n";
}

// Step 1 test: prints the truth table of every gate.
// In: nothing. Out: text on the screen.
void testGates() {
    cout << "--- Step 1: gates ---\n";
    cout << "a b | AND OR NAND NOR XOR XNOR\n";
    for (int a = 0; a < 2; a++) {
        for (int b = 0; b < 2; b++) {
            cout << a << " " << b << " |  "
                 << gateAND(a, b) << "   "
                 << gateOR(a, b) << "    "
                 << gateNAND(a, b) << "    "
                 << gateNOR(a, b) << "    "
                 << gateXOR(a, b) << "    "
                 << gateXNOR(a, b) << "\n";
        }
    }
    cout << "NOT 0 = " << gateNOT(0) << ", NOT 1 = " << gateNOT(1) << "\n\n";
}

// Step 2 test: 5 + 3 should give 8.
// In: nothing. Out: text on the screen.
void testAdder() {
    cout << "--- Step 2: adder (5 + 3) ---\n";
    int five[16] = {1, 0, 1};
    int three[16] = {1, 1};
    int sum[16];
    int carry = adder16(five, three, 0, sum);
    print16(sum);
    cout << "decimal = " << bitsToInt(sum, 16) << ", carry out = " << carry << "\n\n";
}

// Step 3 test: the examples from the assignment.
// In: nothing. Out: text on the screen.
void testMux() {
    cout << "--- Step 3: mux ---\n";
    cout << mux2(0, 1, 0) << "\n";
    cout << mux2(1, 1, 0) << "\n";
    int five[16] = {1, 0, 1};
    int three[16] = {1, 1};
    int out[16];
    mux2_16(0, five, three, out); print16(out);
    mux2_16(1, five, three, out); print16(out);
    cout << mux4(1, 0, 0, 0, 1, 0) << "\n";
    cout << mux4(1, 1, 0, 0, 1, 0) << "\n";
    int zero[16] = {0};
    int one[16] = {1};
    mux4_16(0, 1, zero, five, three, one, out); print16(out);
    mux4_16(1, 0, zero, five, three, one, out); print16(out);
    cout << "\n";
}

// Step 4 test: prints the decoder table.
// In: nothing. Out: text on the screen.
void testDecoder() {
    cout << "--- Step 4: decoder ---\n";
    cout << "en a1 a0 | out0 out1 out2 out3\n";
    for (int en = 0; en < 2; en++) {
        for (int a1 = 0; a1 < 2; a1++) {
            for (int a0 = 0; a0 < 2; a0++) {
                int out[4];
                decoder2to4(a1, a0, en, out);
                cout << " " << en << "  " << a1 << "  " << a0 << " |  "
                     << out[0] << "    " << out[1] << "    "
                     << out[2] << "    " << out[3] << "\n";
            }
        }
    }
    cout << "\n";
}

// Step 5 test: the flip-flop example from the assignment.
// In: nothing. Out: text on the screen (0 1 1 1 0 is expected).
void testFlipFlop() {
    cout << "--- Step 5: flip-flop ---\n";
    DFF f;
    initDFF(f);
    clockDFF(f, 1, 0); cout << f.q << "\n";
    clockDFF(f, 1, 1); cout << f.q << "\n";
    clockDFF(f, 0, 1); cout << f.q << "\n";
    clockDFF(f, 0, 0); cout << f.q << "\n";
    clockDFF(f, 0, 1); cout << f.q << "\n\n";
}

// Step 5 test: write 5 into R0 and 3 into R1, then read all four registers.
// In: nothing. Out: text on the screen.
void testRegFile() {
    cout << "--- Step 5: register file ---\n";
    RegFile rf;
    initRegFile(rf);
    int five[16] = {1, 0, 1};
    int three[16] = {1, 1};

    writeRegFile(rf, 0, 0, 1, five, 0);
    writeRegFile(rf, 0, 0, 1, five, 1);   // R0 = 5
    writeRegFile(rf, 0, 1, 1, three, 0);
    writeRegFile(rf, 0, 1, 1, three, 1);  // R1 = 3

    for (int i = 0; i < 4; i++) {
        int value[16];
        readRegFile(rf, i / 2, i % 2, value);
        cout << "R" << i << " = ";
        print16(value);
    }
    cout << "\n";
}

// Runs all the step tests one after another.
// In: nothing. Out: text on the screen.
void runAllTests() {
    testGates();
    testAdder();
    testMux();
    testDecoder();
    testFlipFlop();
    testRegFile();
}