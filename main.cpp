// main.cpp - opens the program file named on the command line and runs the CPU.
// Use:  ./cpu program1.txt
// Or:   ./cpu --test      (runs the small tests for Steps 1 to 5)

#include <iostream>
#include <string>
#include "loader.h"
#include "cpu.h"
#include "tests.h"
using namespace std;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        cout << "Use: ./cpu program.txt\n";
        cout << "Or:  ./cpu --test\n";
        return 1;
    }

    string fileName = argv[1];

    if (fileName == "--test") {
        runAllTests();
        return 0;
    }

    int count = loadProgram(fileName);
    if (count < 0)
        return 1;   // the error message was already printed

    cout << "Loaded " << count << " instructions from " << fileName << "\n";
    runCpu();
    return 0;
}