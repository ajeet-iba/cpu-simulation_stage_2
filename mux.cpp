// mux.cpp - Step 3: multiplexers (this code was given in the assignment).

#include "mux.h"
#include "gates.h"

// mux2: chooses between two bits.
// sel = 0 -> returns a, sel = 1 -> returns b
int mux2(int sel, int a, int b) {
    int pickA = gateAND(gateNOT(sel), a); // a passes only when sel is 0
    int pickB = gateAND(sel, b);          // b passes only when sel is 1
    return gateOR(pickA, pickB);
}

// mux2_16: chooses between two 16-bit values (one mux2 per bit).
// sel = 0 -> out = a, sel = 1 -> out = b
void mux2_16(int sel, const int a[16], const int b[16], int out[16]) {
    for (int i = 0; i < 16; i++)
        out[i] = mux2(sel, a[i], b[i]);
}

// mux4: chooses one of four bits. (s1 s0) is the choice in binary:
// 00 -> d0, 01 -> d1, 10 -> d2, 11 -> d3
int mux4(int s1, int s0, int d0, int d1, int d2, int d3) {
    int low = mux2(s0, d0, d1);  // choose within d0/d1
    int high = mux2(s0, d2, d3); // choose within d2/d3
    return mux2(s1, low, high);  // choose between the two answers
}

// mux4_16: chooses one of four 16-bit values (one mux4 per bit).
void mux4_16(int s1, int s0, const int d0[16], const int d1[16],
             const int d2[16], const int d3[16], int out[16]) {
    for (int i = 0; i < 16; i++)
        out[i] = mux4(s1, s0, d0[i], d1[i], d2[i], d3[i]);
}