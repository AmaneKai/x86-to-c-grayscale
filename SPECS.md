# Project Specification: `imgCvtGrayDoubleToInt()`

## Overview

Convert a grayscale image from `double` pixels (`0` to `1`) to 8-bit unsigned integer (`uint8_t`) pixels (`0` to `255`).

- **Black:** `0.0` -> `0`
- **Lighter gray:** `0.25` -> `64`
- **Darker gray:** `0.75` -> `191`
- **White:** `1.0` -> `255`

**Warning:** Your copied text omits the ratio and proportion equation image. Check `docs/spec-screenshot.png` to verify the formula between `f` (double pixel) and `i` (integer pixel).

## Hard Requirements

**Warning:** You receive a grade of `0` if you miss any requirement below.

- [ ] Implement `imgCvtGrayDoubleToInt()` in x86-64 assembly.
- [ ] Use functional scalar SIMD registers (registers that hold one floating-point number, such as `XMM0`).
- [ ] Use functional scalar SIMD floating-point instructions.

## Suggested Function Interface

The Canvas specification names `imgCvtGrayDoubleToInt()` without fixing the parameter order. Use a clear signature like the example below:

```c
#include <stdint.h>

extern void imgCvtGrayDoubleToInt(int height, int width, const double *input, uint8_t *output);
```

## Module Responsibilities

### C Program (`src/main.c`)

1. Collect inputs (`height`, `width`, and double pixels).
2. Allocate memory for the input image and output image.
3. Call `imgCvtGrayDoubleToInt()` and pass all parameters.
4. Check the correctness of the output against a C reference calculation.
5. Print the output integer pixels.

### Assembly Function (`src/imgCvtGrayDoubleToInt.asm`)

1. Read each double pixel from the input array.
2. Calculate the mapped value using scalar SIMD instructions.
3. Convert each value into an 8-bit unsigned integer pixel.
4. Store each integer pixel in the output array.

## Sample Test Case

### Input

```text
3 4
0.25 0.35 0.45 0.33
0.55 0.65 0.75 0.33
0.85 0.95 0.15 0.33
```

### Expected Output

```text
64,  89,  114, 84
140, 166, 191, 84
216, 242, 38,  84
```

## Performance Benchmark Plan

1. Time only the assembly function.
2. Run three image sizes (`width * height`): `10 * 10`, `100 * 100`, and `1000 * 1000`.
3. Reduce `1000 * 1000` to the largest size your machine supports if needed.
4. Run each size at least 30 times and compute the average execution time.
5. Use a random number generator to fill test inputs with the same value or different values.

## Submission Checklist

**Warning:** You lose 10 points for each instruction you do not follow.

- [ ] Save the Canvas specification screenshot in `docs/spec-screenshot.png`.
- [ ] Add all C files, x86-64 assembly files, and build files to the GitHub repository.
- [ ] List all group member names in `README.md`.
- [ ] Add execution time results and a short performance analysis to `README.md`.
- [ ] Add the output and correctness check screenshot to `README.md`.
- [ ] Add a 5-to-10-minute video (source code, compilation, and execution for C and x86-64) to `README.md`.
- [ ] Confirm that your instructor can access the GitHub repository.
- [ ] Have only one group member paste the GitHub repository link in Canvas Question 1.
- [ ] Submit the peer evaluation.

## Rubric

| Criterion | Points |
| --- | --- |
| C main program (initialization and parameter passing to C and x86-64) | 25 |
| Correct output (x86-64) | 45 |
| Performance result | 20 |
| Video | 10 |
| Not following instructions | -10 per instruction |
| Missing assembly function, scalar SIMD registers, or scalar SIMD instructions | Grade = 0 |
