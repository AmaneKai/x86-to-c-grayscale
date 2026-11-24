#ifndef IMG_CVT_H
#define IMG_CVT_H

#include <stdint.h>

#ifdef _WIN32
    #define MS_ABI
#else
    #define MS_ABI __attribute__((ms_abi))
#endif

extern MS_ABI void imgCvtGrayDoubleToInt(int height, int width,
                                         const double *input, uint8_t *output);

#endif
