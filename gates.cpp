// gates.cpp - Step 1: the basic logic gates.
// Only gateAND, gateOR and gateNOT use the C++ operators &, | and !.
// Every other gate is built from these three.

#include "gates.h"

// AND gate. In: two bits a and b. Out: 1 only if both are 1.
int gateAND(int a, int b) {
    return a & b;
}

// OR gate. In: two bits a and b. Out: 1 if at least one is 1.
int gateOR(int a, int b) {
    return a | b;
}

// NOT gate. In: one bit a. Out: the opposite bit.
int gateNOT(int a) {
    return !a;
}

// NAND gate. In: two bits. Out: NOT of (a AND b).
int gateNAND(int a, int b) {
    return gateNOT(gateAND(a, b));
}

// NOR gate. In: two bits. Out: NOT of (a OR b).
int gateNOR(int a, int b) {
    return gateNOT(gateOR(a, b));
}

// XOR gate. In: two bits. Out: 1 if the bits are different.
// Built as (a OR b) AND (a NAND b).
int gateXOR(int a, int b) {
    return gateAND(gateOR(a, b), gateNAND(a, b));
}

// XNOR gate. In: two bits. Out: 1 if the bits are the same (NOT of XOR).
int gateXNOR(int a, int b) {
    return gateNOT(gateXOR(a, b));
}