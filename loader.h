#ifndef LOADER_H
#define LOADER_H

#include <string>

// The program memory: up to 256 instructions, 16 bits each.
extern int memory[256][16];
// The text of each instruction (only used for printing).
extern std::string programText[256];

void storeWord(int addr, int word);
void readMemory(int addr, int out[16]);
void fillWithHalt();
int loadProgram(const std::string &filename);

#endif