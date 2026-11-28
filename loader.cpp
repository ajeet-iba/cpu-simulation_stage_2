// loader.cpp - Step 6: the memory and reading the program file.
// Normal C++ arithmetic is allowed in this file.

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "loader.h"
using namespace std;

int memory[256][16];     // up to 256 instructions, each 16 bits
string programText[256]; // the text of each instruction, for printing

// Turns a number into 16 bits and stores them in memory.
// In: the address addr (0 to 255) and the number word.
// Out: memory[addr] holds the bits (index 0 is the smallest bit).
void storeWord(int addr, int word) {
    for (int i = 0; i < 16; i++) {
        memory[addr][i] = word % 2;
        word = word / 2;
    }
}

// Copies one memory word into out[].
// In: the address addr. Out: out[0..15] gets the 16 bits.
void readMemory(int addr, int out[16]) {
    for (int i = 0; i < 16; i++)
        out[i] = memory[addr][i];
}

// Fills every memory location with HALT, so the CPU always stops.
// In: nothing. Out: memory and programText are changed.
void fillWithHalt() {
    for (int addr = 0; addr < 256; addr++) {
        storeWord(addr, 3 * 16384);
        programText[addr] = "HALT";
    }
}

// Prints an error message for a line of the file.
// In: the line number and the message. Out: one line of text on the screen.
void printError(int lineNumber, const string &message) {
    cout << "Error on line " << lineNumber << ": " << message << "\n";
}

// Reads the next word from a line.
// In: the stream of words. Out: the word, and returns 1 if there was one, else 0.
int readWord(istringstream &words, string &word) {
    if (words >> word)
        return 1;
    return 0;
}

// Checks if a character is a digit.
// In: one character. Out: 1 if it is '0' to '9', else 0.
int isDigitChar(char c) {
    if (c < '0')
        return 0;
    if (c > '9')
        return 0;
    return 1;
}

// Reads a register name like R2 from the line.
// In: the words of the line and the line number.
// Out: returns 1 and gives the register number in reg, or prints an error and returns 0.
int getRegister(istringstream &words, int lineNumber, int &reg) {
    string word;
    if (readWord(words, word) == 0) {
        printError(lineNumber, "missing register");
        return 0;
    }
    if (word.size() == 2) {
        if (word[0] == 'R') {
            if (word[1] >= '0') {
                if (word[1] <= '3') {
                    reg = word[1] - '0';
                    return 1;
                }
            }
        }
    }
    printError(lineNumber, "bad register " + word + " (use R0 to R3)");
    return 0;
}

// Reads a number from the line (it must be from 0 to 4095).
// In: the words of the line and the line number.
// Out: returns 1 and gives the number in number, or prints an error and returns 0.
int getNumber(istringstream &words, int lineNumber, int &number) {
    string word;
    if (readWord(words, word) == 0) {
        printError(lineNumber, "missing number");
        return 0;
    }

    int start = 0;
    int negative = 0;
    if (word[0] == '-') {
        negative = 1;
        start = 1;
    }
    if (start >= (int)word.size()) {
        printError(lineNumber, "bad number " + word);
        return 0;
    }

    int value = 0;
    for (int i = start; i < (int)word.size(); i++) {
        if (isDigitChar(word[i]) == 0) {
            printError(lineNumber, "bad number " + word);
            return 0;
        }
        value = value * 10 + (word[i] - '0');
        if (value > 100000)
            value = 100000; // stops the number from getting too big
    }

    int outside = 0;
    if (negative == 1)
        outside = 1;
    if (value > 4095)
        outside = 1;
    if (outside == 1) {
        printError(lineNumber, "number " + word + " is outside 0 to 4095");
        return 0;
    }
    number = value;
    return 1;
}

// Reads the program file and stores every instruction in memory.
// In: the file name. Out: returns the number of instructions loaded,
// or -1 if the file has a mistake (an error message is printed first).
int loadProgram(const string &filename) {
    ifstream file(filename.c_str());
    if (file.is_open() == false) {
        cout << "Error: cannot open file " << filename << "\n";
        return -1;
    }

    fillWithHalt();

    string line;
    int lineNumber = 0;
    int count = 0;

    while (getline(file, line)) {
        lineNumber++;

        // replace commas (and a possible \r) with spaces
        for (int i = 0; i < (int)line.size(); i++) {
            if (line[i] == ',')
                line[i] = ' ';
            if (line[i] == '\r')
                line[i] = ' ';
        }

        istringstream words(line);
        string name;
        if (readWord(words, name) == 0)
            continue; // empty line, skip it

        if (count == 256) {
            printError(lineNumber, "too many instructions (the memory holds 256)");
            return -1;
        }

        int word = 0;
        ostringstream text;
        int dest = 0;
        int src1 = 0;
        int src2 = 0;
        int number = 0;

        int isArithmetic = 0;
        if (name == "ADD")
            isArithmetic = 1;
        if (name == "SUB")
            isArithmetic = 1;

        if (name == "LOAD") {
            if (getRegister(words, lineNumber, dest) == 0)
                return -1;
            if (getNumber(words, lineNumber, number) == 0)
                return -1;
            word = 0 * 16384 + dest * 4096 + number;
            text << "LOAD R" << dest << ", " << number;
        } else if (isArithmetic == 1) {
            if (getRegister(words, lineNumber, dest) == 0)
                return -1;
            if (getRegister(words, lineNumber, src1) == 0)
                return -1;
            if (getRegister(words, lineNumber, src2) == 0)
                return -1;
            int opcode = 1;
            if (name == "SUB")
                opcode = 2;
            word = opcode * 16384 + dest * 4096 + src1 * 1024 + src2 * 256;
            text << name << " R" << dest << ", R" << src1 << ", R" << src2;
        } else if (name == "HALT") {
            word = 3 * 16384;
            text << "HALT";
        } else {
            printError(lineNumber, "unknown instruction " + name);
            return -1;
        }

        storeWord(count, word);
        programText[count] = text.str();
        count++;
    }

    return count;
}