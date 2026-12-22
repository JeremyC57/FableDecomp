// Behaviour test for 0x00C400D0 filter3dGetFilterPair, linked against the row object
#define FABLE_RETAIL_FILTER3D
#include "engine/CSalHrtf.h"
#include <stdio.h>

static FirFilter s_speakers[400];
static FirFilter s_headphones[400];
static float s_lastAzimuth;
extern "C" {
const FirFilter* g_pFilterLib = s_speakers;
const FirFilter* g_pFilterLibHeadphones = s_headphones;
int __cdecl filter3dGetIndex(float fAzimuth, float fElevation)   // stub: records the (folded) azimuth
{
    s_lastAzimuth = fAzimuth;
    return (int)(fAzimuth + 180.0f) + (int)fElevation;
}
}

int main()
{
    int ok = 1;
    const FirFilter* a = 0;
    const FirFilter* b = 0;
    ok &= sizeof(FirFilter) == 0x34;
    filter3dGetFilterPair(1, 10.0f, 0.0f, &a, &b);
    ok &= a == &s_headphones[190] && b == &s_headphones[191];
    filter3dGetFilterPair(4, 120.0f, 0.0f, &a, &b);              // stereo: no folding
    ok &= s_lastAzimuth == 120.0f && a == &s_speakers[300] && b == &s_speakers[301];
    filter3dGetFilterPair(8, 120.0f, 0.0f, &a, &b);              // folded to 60
    ok &= s_lastAzimuth == 60.0f && a == &s_speakers[240] && b == &s_speakers[241];
    filter3dGetFilterPair(64, -150.0f, 2.0f, &a, &b);            // folded to -30: negative, swapped
    ok &= s_lastAzimuth == -30.0f && b == &s_speakers[152] && a == &s_speakers[153];
    a = b = 0;
    filter3dGetFilterPair(2, 10.0f, 0.0f, &a, &b);               // unknown configuration: untouched
    ok &= a == 0 && b == 0;
    printf(ok ? "00c400d0_TEST PASS\n" : "00c400d0_TEST FAIL\n");
    return ok ? 0 : 1;
}
