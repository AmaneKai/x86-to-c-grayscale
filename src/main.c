#define _POSIX_C_SOURCE 199309L
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
    #define WIN32_LEAN_AND_MEAN
    #include <windows.h>
#endif

#include "imgCvtGrayDoubleToInt.h"

struct Image_Buffers {
    double *input;
    uint8_t *asm_out;
    uint8_t *c_out;
    size_t total;
    int height;
    int width;
};

void buf_free(struct Image_Buffers *b)
{
    free(b->input);
    free(b->asm_out);
    free(b->c_out);
    *b = (struct Image_Buffers){0};
}

int buf_alloc(struct Image_Buffers *b, int height, int width)
{
    *b = (struct Image_Buffers){0};

    if (height <= 0 || width <= 0 ||
        (size_t)height > SIZE_MAX / (size_t)width / sizeof(double)) {
        fprintf(stderr, "Invalid image dimensions.\n");
        return 0;
    }

    b->height = height;
    b->width = width;
    b->total = (size_t)height * (size_t)width;
    b->input = malloc(b->total * sizeof(double));
    b->asm_out = malloc(b->total);
    b->c_out = malloc(b->total);

    if (!b->input || !b->asm_out || !b->c_out) {
        perror("Out of memory");
        buf_free(b);
        return 0;
    }

    return 1;
}

int buf_read(struct Image_Buffers *b)
{
    for (size_t j = 0; j < b->total; ++j) {
        if (scanf("%lf", &b->input[j]) != 1) {
            fprintf(stderr, "Failed to read pixel %zu.\n", j);
            return 0;
        }
    }

    return 1;
}

MS_ABI void convert_c(int height, int width, const double *input,
                      uint8_t *output)
{
    size_t total = (size_t)height * (size_t)width;
    for (size_t j = 0; j < total; ++j) {
        double v = input[j] * 255.0;

        if (!(v > 0.0)) {
            v = 0.0;
        } else if (v > 255.0) {
            v = 255.0;
        }

        output[j] = (uint8_t)rint(v);
    }
}

void report_image(int height, int width, const uint8_t *pixels)
{
    printf("\nConverted Output (%d x %d):\n", height, width);
    for (int r = 0; r < height; ++r) {
        for (int c = 0; c < width; ++c)
            printf("%3u%s", pixels[(size_t)r * width + c],
                   (c + 1 < width) ? ", " : "");
        printf("\n");
    }
}

size_t report_check(size_t total, const uint8_t *asm_out, const uint8_t *c_out)
{
    size_t bad = 0;
    for (size_t j = 0; j < total; ++j)
        bad += (asm_out[j] != c_out[j]);

    printf("\nCorrectness check: %s (%zu/%zu mismatches)\n",
           bad ? "FAILED" : "PASSED", bad, total);

    return bad;
}

double now_ms(void)
{
#ifdef _WIN32
    static LARGE_INTEGER freq;
    LARGE_INTEGER count;

    if (freq.QuadPart == 0)
        QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&count);

    return (double)count.QuadPart / (double)freq.QuadPart * 1e3;
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);

    return ts.tv_sec * 1e3 + ts.tv_nsec / 1e6;
#endif
}

double time_ms(MS_ABI void (*fn)(int, int, const double *, uint8_t *),
               int n, const double *input, uint8_t *output, int runs)
{
    fn(n, n, input, output);

    double start = now_ms();
    for (int r = 0; r < runs; ++r)
        fn(n, n, input, output);

    return (now_ms() - start) / runs;
}

void benchmark_run(MS_ABI void (*asm_fn)(int, int, const double *, uint8_t *),
                   MS_ABI void (*c_fn)(int, int, const double *, uint8_t *),
                   int runs)
{
    printf("\nBenchmark (average over %d runs):\n", runs);
    printf("%-10s | %-12s | %s\n", "Size", "ASM (ms)", "C (ms)");

    for (int n = 10; n <= 1000; n *= 10) {
        size_t total = (size_t)n * (size_t)n;
        double *input = malloc(total * sizeof(double));
        uint8_t *output = malloc(total);

        if (!input || !output) {
            perror("Out of memory");
            free(input);
            free(output);
            return;
        }

        for (size_t j = 0; j < total; ++j)
            input[j] = (double)rand() / RAND_MAX;

        printf("%4dx%-5d | %12.6f | %12.6f\n", n, n,
               time_ms(asm_fn, n, input, output, runs),
               time_ms(c_fn, n, input, output, runs));

        free(input);
        free(output);
    }
}

int main(void)
{
    int height, width;
    if (scanf("%d %d", &height, &width) != 2)
        return 1;

    struct Image_Buffers buf;
    if (!buf_alloc(&buf, height, width))
        return 1;

    if (!buf_read(&buf)) {
        buf_free(&buf);
        return 1;
    }

    imgCvtGrayDoubleToInt(height, width, buf.input, buf.asm_out);
    convert_c(height, width, buf.input, buf.c_out);

    report_image(height, width, buf.asm_out);
    size_t bad = report_check(buf.total, buf.asm_out, buf.c_out);
    benchmark_run(imgCvtGrayDoubleToInt, convert_c, 30);

    buf_free(&buf);

    return bad ? 1 : 0;
}
