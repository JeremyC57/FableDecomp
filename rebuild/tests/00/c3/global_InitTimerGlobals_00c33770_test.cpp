// Behaviour test for 0x00C33770 InitTimerGlobals, linked against the row object: mode HRTF_FULL, both filter libraries at the filter table
#define FABLE_RETAIL_FILTER3D
#include "engine/CSalHrtf.h"
#include <cstdio>
extern "C" {
HrtfMode g_HRTFMode = HRTF_NONE;
const FirFilter* g_pFilterLib = 0;
const FirFilter* g_pFilterLibHeadphones = 0;
const FirFilter filter44[2 * 1111] = { { { 1 }, 2 } };
}
void InitTimerGlobals();
int main()
{
    InitTimerGlobals();
    if (g_HRTFMode != HRTF_FULL || g_pFilterLib != filter44 || g_pFilterLibHeadphones != filter44) { std::printf("00c33770_TEST FAIL\n"); return 1; }
    std::printf("00c33770_TEST PASS\n");
    return 0;
}
