#ifndef MUX_H
#define MUX_H

int mux2(int sel, int a, int b);
void mux2_16(int sel, const int a[16], const int b[16], int out[16]);
int mux4(int s1, int s0, int d0, int d1, int d2, int d3);
void mux4_16(int s1, int s0, const int d0[16], const int d1[16],
             const int d2[16], const int d3[16], int out[16]);

#endif