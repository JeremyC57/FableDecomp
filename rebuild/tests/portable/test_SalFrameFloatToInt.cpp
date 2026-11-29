// test_SalFrameFloatToInt.cpp -- dual-path test of libpk/SalFrameFloatToInt.h: both kernel macros (SSE2 cvtps2dq, SSE+MMX
// cvtps2pi) on 128-entry blocks of ties of both parities, negatives, small fractions, values at and beyond the 32-bit limits and
// NaN, against a plain round-to-nearest-even reference and (dual) the fable_portable twin. The source block must come back
// unchanged. Every kernel needs SSE2 / SSE (the lane runs on an SSE2 host); MXCSR is the CRT default (round to nearest).
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "libpk/SalFrameFloatToInt.h"
#include "fable_test_mode.h"
typedef int i32;
static int g_bad = 0;
static unsigned int g_seed = 2463534242u;
static unsigned int Rand() { g_seed = g_seed * 1103515245u + 12345u; return g_seed >> 8; }
static i32 RefRound(float f)                       // round half to even; NaN and out of range: the integer indefinite
{
    if (!(f >= -2147483648.0f && f < 2147483648.0f)) return (i32)0x80000000u;
    double r = (double)f, fl = floor(r), frac = r - fl;
    if (frac > 0.5 || (frac == 0.5 && fmod(fl, 2.0) != 0.0)) fl += 1.0;
    return (i32)fl;
}
static void Expect(const void* got, const void* want, unsigned int bytes, const char* what)
{
    if (memcmp(got, want, bytes) != 0) {
        const i32* g = (const i32*)got; const i32* w = (const i32*)want;
        for (unsigned int i = 0; i < bytes / 4; ++i)
            if (g[i] != w[i]) { printf("  %s: entry %u got %08X want %08X\n", what, i, (unsigned)g[i], (unsigned)w[i]); break; }
        ++g_bad;
    }
}
// kernel wrappers: each macro on the wrapper's own parameters, as the libpk row uses them
static void F2I2(const float* src, i32* dst) {
    LIBPK_SSE2_CONVERT_FLOAT128_TO_INT(src, dst);
}
static void F2I1(const float* src, i32* dst) {
    LIBPK_SSE_CONVERT_FLOAT128_TO_INT(src, dst);
}
int main()
{
    FABLE_TEST_ALIGN16 float fa[128], keep[128];
    FABLE_TEST_ALIGN16 i32 got[128], want[128];
    static const float special[] = { 0.5f, 1.5f, 2.5f, 3.5f, -0.5f, -1.5f, -2.5f, -3.5f, 0.49999997f, -0.49999997f, 1e-30f,
                                     2147483520.0f, -2147483648.0f, 2147483648.0f, 3e9f, -3e9f, 8388607.5f, -8388608.5f };
    const int nspecial = (int)(sizeof special / sizeof special[0]);
    for (int round = 0; round < 4; ++round) {
        for (int i = 0; i < 128; ++i)
            fa[i] = i < nspecial ? special[i] : (float)(i32)(Rand() & 0xFFFFF) / (round + 3.0f) - 50000.0f;
        { unsigned int nan = 0x7FC00000u, inf = 0xFF800000u; memcpy(&fa[nspecial], &nan, 4); memcpy(&fa[nspecial + 1], &inf, 4); }
        memcpy(keep, fa, sizeof keep);
        for (int i = 0; i < 128; ++i) want[i] = RefRound(fa[i]);
        memset(got, 0x55, sizeof got); F2I2(fa, got); Expect(got, want, sizeof got, "SSE2_CONVERT_FLOAT128_TO_INT");
        Expect(fa, keep, sizeof fa, "SSE2 source unchanged");
        memset(got, 0x55, sizeof got); F2I1(fa, got); Expect(got, want, sizeof got, "SSE_CONVERT_FLOAT128_TO_INT");
        Expect(fa, keep, sizeof fa, "SSE source unchanged");
#ifdef FABLE_TEST_DUAL
        { FABLE_TEST_ALIGN16 i32 twin[128]; fable_portable::ConvertFloat128ToIntNearestCopy(fa, twin);
          F2I2(fa, got); Expect(got, twin, sizeof got, "twin v SSE2"); F2I1(fa, got); Expect(got, twin, sizeof got, "twin v SSE"); }
#endif
    }
    // after the MMX kernel (emms) the x87 stack must be usable
    {
        float x = 1.25f, y = (float)(i32)3 * x;
        if (y != 3.75f) { printf("  x87 unusable after emms\n"); ++g_bad; }
    }
    printf("test_SalFrameFloatToInt %s: %s\n", kFableTestMode, g_bad ? "FAIL" : "PASS");
    return g_bad ? 1 : 0;
}
