// arith.cpp - Step 2: the adders.
// Everything here is built from the gate functions.

#include "arith.h"
#include "gates.h"

// Half adder. In: two bits a and b.
// Out: a SumCarry with sum = a XOR b and carry = a AND b.
SumCarry halfAdder(int a, int b) {
    SumCarry result;
    result.sum = gateXOR(a, b);
    result.carry = gateAND(a, b);
    return result;
}

// Full adder. In: bits a, b and the carry-in cin.
// Out: a SumCarry. Built from 2 half adders and 1 OR gate.
SumCarry fullAdder(int a, int b, int cin) {
    SumCarry first = halfAdder(a, b);
    SumCarry second = halfAdder(first.sum, cin);
    SumCarry result;
    result.sum = second.sum;
    result.carry = gateOR(first.carry, second.carry);
    return result;
}

// 16-bit adder. In: two 16-bit values a and b (index 0 is the smallest bit)
// and a carry-in cin. Out: the 16-bit answer is stored in sum[],
// and the function returns the last carry.
// It is 16 full adders in a chain, from bit 0 up to bit 15.
int adder16(const int a[16], const int b[16], int cin, int sum[16]) {
    int carry = cin;
    for (int i = 0; i < 16; i++) {
        SumCarry bitResult = fullAdder(a[i], b[i], carry);
        sum[i] = bitResult.sum;
        carry = bitResult.carry;
    }
    return carry;
}