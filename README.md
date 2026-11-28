# Tiny CPU: Fetch, Decode, Execute (Stage 2)

A small CPU simulation in C++. It is built step by step from logic gates
(AND, OR, NOT). The program reads a text file with instructions, runs them
one at a time, and shows what happens at each step.

## Instructions the CPU understands

| Instruction         | Meaning                       |
|---------------------|-------------------------------|
| LOAD dest, number   | put a number (0 to 4095) in a register |
| ADD dest, src1, src2| dest = src1 + src2            |
| SUB dest, src1, src2| dest = src1 - src2            |
| HALT                | stop                          |

Registers: R0, R1, R2, R3 (16 bits each).

## How it is built

| File             | What it does                                   |
|------------------|------------------------------------------------|
| gates.cpp/.h     | Step 1: logic gates                            |
| arith.cpp/.h     | Step 2: half adder, full adder, 16-bit adder   |
| mux.cpp/.h       | Step 3: multiplexers (given code)              |
| decoder.cpp/.h   | Step 4: 2-to-4 decoder                         |
| flipflop.cpp/.h  | D flip-flop (given code)                       |
| registers.cpp/.h | 16-bit register and register file              |
| loader.cpp/.h    | Step 6: reads the program file into memory     |
| cpu.cpp/.h       | Steps 7 and 8: fetch, decode, execute          |
| tests.cpp/.h     | small tests for Steps 1 to 5                   |
| main.cpp         | opens the file given on the command line       |

All logic uses the gate functions. Only gateAND, gateOR and gateNOT use
the C++ operators &, | and !.

## How to compile

```
g++ -std=c++11 main.cpp gates.cpp arith.cpp mux.cpp decoder.cpp flipflop.cpp registers.cpp loader.cpp cpu.cpp tests.cpp -o cpu
```

## How to run

```
./cpu program1.txt
./cpu program2.txt
./cpu program3.txt
./cpu program4.txt
./cpu --test
```

`./cpu --test` runs the tests for Steps 1 to 5 (gate tables, adder, mux,
decoder, flip-flop and register file).

## Test files

- program1.txt - LOAD and ADD (Sample 1)
- program2.txt - subtraction, a negative answer, and the same register
  used as input and output (Sample 2)
- program3.txt - a mistake in the file, shows an error (Sample 3)
- program4.txt - my own program (8 instructions, uses LOAD, ADD and SUB)

The output of each run is saved in output1.txt to output4.txt.

## Subtraction

The CPU subtracts with the same adder it uses for ADD. It does
A + (NOT B) + 1. The explanation with a 5 - 3 example is in
explanation.txt.

## Note on AI

This project was done with AI assistance.