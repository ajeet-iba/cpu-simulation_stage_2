// flipflop.cpp - Step 5: the D flip-flop (this code was given in the assignment).

#include "flipflop.h"

// initDFF: sets the stored bit to 0 and the clock memory to 0.
void initDFF(DFF &f) { f.q = 0; f.prevClk = 0; }

// clockDFF: saves d into the flip-flop only when the clock goes from 0 to 1.
void clockDFF(DFF &f, int d, int clk) {
    if (f.prevClk == 0 && clk == 1) { // clock just went from 0 to 1
        f.q = d;                      // save the new bit
    }
    f.prevClk = clk;
}