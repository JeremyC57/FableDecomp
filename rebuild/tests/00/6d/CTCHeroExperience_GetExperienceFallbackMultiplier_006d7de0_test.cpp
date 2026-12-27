// Behaviour test for 0x006D7DE0 CTCHeroExperience::GetExperienceFallbackMultiplier: links the row object. The test checks the multiplier that reaches the private lookup: param / unit + 1, cut to a long, at least 1.
// No class body is defined here: the functions are reached through extern "C" __fastcall names mapped by /alternatename (ecx = this, edx unused, the
//   arguments popped by the callee: the __thiscall frame); the offsets are those of Fable.exe.
#include <stdio.h>
#include <string.h>

static long g_self[24];
static long g_def[32];
static long g_asked = 0;
static int g_calls = 0;
extern "C" long __fastcall fallback_for(void* self, int edx_unused, long multiplier) { if (self != g_self) g_calls = -100; ++g_calls; g_asked = multiplier; return multiplier * 10; }
extern "C" long __fastcall row(void* self);
#pragma comment(linker, "/alternatename:?GetExperienceFallbackMultiplierForMultiplier@CTCHeroExperience@@ABEJJ@Z=@fallback_for@12")
#pragma comment(linker, "/alternatename:@row@4=?GetExperienceFallbackMultiplier@CTCHeroExperience@@QBEJXZ")

int main(void)
{
    int bad = 0;
    *(void**)((char*)g_self + 0x54) = g_def;                 // PDef
    *(float*)((char*)g_def + 0x64) = 2.0f;                   // ExperienceMultiplierParamPerUnitComboMultiplier
    float* param = (float*)((char*)g_self + 0x30);           // ExperienceMultiplierParam
    *param = 7.0f;                                           // 3.5 + 1
    if (row(g_self) != 40 || g_asked != 4) bad = 1;
    *param = 6.0f;                                           // 3 + 1
    if (row(g_self) != 40 || g_asked != 4) bad = 2;
    *param = -9.0f;                                          // below 1
    if (row(g_self) != 10 || g_asked != 1) bad = 3;
    if (g_calls != 3) bad = 4;
    if (bad) { printf("006d7de0_TEST FAIL %d\n", bad); return 1; }
    printf("006d7de0_TEST PASS\n");
    return 0;
}
