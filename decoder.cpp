// decoder.cpp - Step 4: the 2-to-4 decoder.

#include "decoder.h"
#include "gates.h"

// 2-to-4 decoder. In: a 2-bit number (a1 a0) and an enable bit en.
// Out: out[0..3]. Exactly one line is 1 when en = 1, and all are 0 when en = 0.
// Built with AND and NOT gates only.
void decoder2to4(int a1, int a0, int en, int out[4]) {
    int notA1 = gateNOT(a1);
    int notA0 = gateNOT(a0);

    out[0] = gateAND(en, gateAND(notA1, notA0));
    out[1] = gateAND(en, gateAND(notA1, a0));
    out[2] = gateAND(en, gateAND(a1, notA0));
    out[3] = gateAND(en, gateAND(a1, a0));
}