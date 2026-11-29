// Behaviour test for 0x00C6B260 salFrameFloatToInt (libpk / GameCODA SalFrame.cpp): every path rounds the 128 floats of the source
// to nearest 32-bit integers in the destination (ties to even), leaves the source alone, and the SIMD paths force round-to-nearest
// in MXCSR and restore the caller's rounding bits afterwards. The loops are modelled in C (the kernels are graded byte-exact and
// dual-path tested in rebuild/tests/portable/test_SalFrameFloatToInt.cpp), the MXCSR as a word.
#include <cstdio>
static bool g_cpuDetected = false, g_cpuHasSSE = false, g_cpuHasSSE2 = false;
static int g_detects = 0;
static unsigned int g_mxcsr = 0x1F80;
static void DetectCpu() { ++g_detects; g_cpuDetected = true; }
static int RoundNearest(float f)
{
    double d = (double)f;
    double fl = (double)(long)d; if (fl > d) fl -= 1.0;
    double frac = d - fl;
    long r = (long)fl;
    if (frac > 0.5 || (frac == 0.5 && (r & 1))) ++r;
    return (int)r;
}
static void Kernel(const float* src, int* dst)
{
    unsigned int saved = g_mxcsr & 0x6000;
    g_mxcsr &= 0xFFFF9FFF;
    for (int i = 0; i < 128; ++i) dst[i] = RoundNearest(src[i]);
    g_mxcsr = (g_mxcsr & 0xFFFF9FFF) | saved;
}
static void salFrameFloatToInt(int* pDest, const float* pfSource)
{
    if (!g_cpuDetected) DetectCpu();
    if (g_cpuHasSSE2 || g_cpuHasSSE) Kernel(pfSource, pDest);
    else for (unsigned long i = 0; i < 128; ++i) pDest[i] = RoundNearest(pfSource[i]);
}
int main()
{
    float src[128]; int dst[128];
    for (int i = 0; i < 128; ++i) src[i] = (float)(i - 64) * 0.5f;
    for (int path = 0; path < 3; ++path) {
        g_cpuDetected = false; g_cpuHasSSE2 = path == 0; g_cpuHasSSE = path == 1; g_mxcsr = 0x1F80 | 0x2000;
        for (int i = 0; i < 128; ++i) dst[i] = 0x55555555;
        salFrameFloatToInt(dst, src);
        for (int i = 0; i < 128; ++i)
            if (dst[i] != RoundNearest(src[i])) { std::printf("00c6b260 FAIL path %d at %d\n", path, i); return 1; }
        if (src[1] != -31.5f) { std::printf("00c6b260 FAIL source changed\n"); return 1; }
        if ((g_mxcsr & 0x6000) != 0x2000) { std::printf("00c6b260 FAIL rounding not restored\n"); return 1; }
    }
    if (g_detects != 3) { std::printf("00c6b260 FAIL detection\n"); return 1; }
    if (RoundNearest(2.5f) != 2 || RoundNearest(3.5f) != 4 || RoundNearest(-2.5f) != -2) { std::printf("00c6b260 FAIL ties\n"); return 1; }
    std::printf("00c6b260_TEST PASS\n");
    return 0;
}