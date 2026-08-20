#pragma once

#include <stddef.h>

#define __MSL_CAT_(A, B) A##B
#define __MSL_CAT(A, B) __MSL_CAT_(A, B)
#define __MSL_CAT3(A, B, C) __MSL_CAT(__MSL_CAT(A, B), C)
#define __MSL_CAT4(A, B, C, D) __MSL_CAT(__MSL_CAT(__MSL_CAT(A, B), C), D)

static inline size_t round_up_pow2(size_t x)
{
    --x;
    x |= x >> 1;
    x |= x >> 2;
    x |= x >> 4;
    x |= x >> 8;
    x |= x >> 16;
    x |= x >> 32;
    ++x;
    return x;
}
