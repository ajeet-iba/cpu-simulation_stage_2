#ifndef FLIPFLOP_H
#define FLIPFLOP_H

struct DFF {
    int q;       // the stored bit
    int prevClk; // the clock value from the last call
};

void initDFF(DFF &f);
void clockDFF(DFF &f, int d, int clk);

#endif