# x86-to-C Grayscale Image Converter

This project converts grayscale `double` pixels (`0` to `1`) into 8-bit unsigned integer pixels (`0` to `255`).
A C program handles inputs, memory, timing, and output display.
An x86-64 assembly function (`imgCvtGrayDoubleToInt()`) converts each pixel using scalar SIMD instructions.
(SIMD means Single Instruction, Multiple Data.)

## Group Members

- Ramil Carlos Ranara
- Nash Radley Agraviador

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

![Program output and correctness check](output-check.png)

## Execution Time and Performance Analysis

Each test runs 30 times to compute the average execution time.

| Image Size (`width x height`) | Runs | Assembly Average Time (ms) | C Reference Average Time (ms) |
| --- | --- | --- | --- |
| `10 x 10` | 30 | 0.000137 | 0.000593 |
| `100 x 100` | 30 | 0.007667 | 0.034460 |
| `1000 x 1000` | 30 | 0.491527 | 2.036187 |

### Performance Analysis

As the image gets bigger, the execution time grows for both versions because there are more pixels to convert. Each size has 100 times more pixels than the one before, and the time grows by about 55 to 65 times. The assembly version is about 4 times faster than the C version at every size, because its loop is short and uses scalar SIMD instructions directly, while the C version does extra work for each pixel, such as calling rint() to round.

## Video Walkthrough

**Warning:** Your instructor must have access to the video link.

Watch the video showing the source code, compilation, and execution of the C and x86-64 program:

- [\[YouTube Demo\]](https://youtu.be/3RjFZlAeGtM)
