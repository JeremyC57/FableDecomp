// test_GFInitVectorMathCPUID.cpp -- dual-path test of engine/GFInitVectorMathCPUID.h: the asm probe and the twin report
// the same CPUID.1:EDX.SSE bit where the twin can run CPUID (FABLE_PORTABLE_CPUID_SSE_PROBE; where it cannot, as under VC7.1,
// the twin leaves the flag unchanged), a set flag stays set, and the result is stable across calls.
#include <stdio.h>
#include "engine/GFInitVectorMathCPUID.h"
#include "fable_test_mode.h"
static bool g_flag;                                     // a global byte, as g_SSEAvailable
static bool Probe() { g_flag = false;
    GF_CPUID_DETECT_SSE(g_flag);
return g_flag; }
static bool ProbeSet() { g_flag = true;
    GF_CPUID_DETECT_SSE(g_flag);
return g_flag; }
int main()
{
    int bad = 0;
    bool first = Probe();
    if (Probe() != first) ++bad;
    if (!ProbeSet()) ++bad;                             // never clears the flag
#ifdef FABLE_TEST_DUAL
    bool twin = false;
    fable_portable::CpuidDetectSSE(twin);
#if FABLE_PORTABLE_CPUID_SSE_PROBE
    if (twin != first) { printf("  asm %d, twin %d\n", (int)first, (int)twin); ++bad; }
#else
    if (twin) { printf("  twin without a CPUID route set the flag\n"); ++bad; }
    bool twinSet = true;
    fable_portable::CpuidDetectSSE(twinSet);
    if (!twinSet) ++bad;                                // never clears the flag
#endif
#endif
    printf("test_GFInitVectorMathCPUID %s: %s (SSE %s)\n", kFableTestMode, bad ? "FAIL" : "PASS", first ? "yes" : "no");
    return bad ? 1 : 0;
}
