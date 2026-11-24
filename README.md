# x86-to-C Grayscale Image Converter

This project converts grayscale `double` pixels (`0` to `1`) into 8-bit unsigned integer pixels (`0` to `255`).
A C program handles inputs, memory, timing, and output display.
An x86-64 assembly function (`imgCvtGrayDoubleToInt()`) converts each pixel using scalar SIMD instructions.
(SIMD means Single Instruction, Multiple Data.)

## Group Members

- [Member 1 Full Name]
- [Member 2 Full Name]

## Requirements

- `GCC` (C compiler)
- `NASM` (x86-64 assembler)
- `Make` (build tool)

## How to Build and Run

1. Clone this repository.
2. Open a terminal in the repository root folder.
3. Run `make` to compile the C and x86-64 files.
4. Run `make run` to execute the program.
5. Run `make clean` to delete compiled files.

## Correctness Check Output

The screenshot below shows the program output and correctness check.

![Program output and correctness check](docs/output-check.png)

## Execution Time and Performance Analysis

Each test runs 30 times to compute the average execution time.

| Image Size (`width x height`) | Runs | Assembly Average Time (ms) | C Reference Average Time (ms) |
| --- | --- | --- | --- |
| `10 x 10` | 30 | [Value] | [Value] |
| `100 x 100` | 30 | [Value] | [Value] |
| `1000 x 1000` | 30 | [Value] | [Value] |

### Performance Analysis

[Write 3 to 5 short sentences explaining how execution time scales as image size grows and how assembly compares to C.]

## Video Walkthrough

**Warning:** Your instructor must have access to the video link.

Watch the 5-to-10-minute video showing the source code, compilation, and execution of the C and x86-64 program:

- [Paste your video link here]
