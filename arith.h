#ifndef ARITH_H
#define ARITH_H

struct SumCarry { int sum; int carry; };

SumCarry halfAdder(int a, int b);
SumCarry fullAdder(int a, int b, int cin);
int adder16(const int a[16], const int b[16], int cin, int sum[16]);

#endif