// Behaviour test for 0x006D7E10 CTCHeroExperience::GetExperienceMultiplierFallbackIndex: links the row object. The test checks the multiplier that reaches the private lookup and the place of its answer in PDef->FallbackMultipliers (the size when it is absent).
// No class body is defined here: the functions are reached through extern "C" __fastcall names mapped by /alternatename (ecx = this, edx unused, the
//   arguments popped by the callee: the __thiscall frame); the offsets are those of Fable.exe.
#include <stdio.h>
#include <string.h>

static long g_self[24];
static long g_def[32];
static long g_list[7] = { 1, 5, 10, 25, 50, 75, 100 };
static long g_asked = 0;
static long g_answer = 0;
extern "C" long __fastcall fallback_for(void* self, int edx_unused, long multiplier) { g_asked = self == g_self ? multiplier : -1; return g_answer; }
extern "C" long __fastcall row(void* self);
#pragma comment(linker, "/alternatename:?GetExperienceFallbackMultiplierForMultiplier@CTCHeroExperience@@ABEJJ@Z=@fallback_for@12")
#pragma comment(linker, "/alternatename:@row@4=?GetExperienceMultiplierFallbackIndex@CTCHeroExperience@@QBEJXZ")

int main(void)
{
    int bad = 0;
    *(void**)((char*)g_self + 0x54) = g_def;                 // PDef
    *(float*)((char*)g_def + 0x64) = 0.5f;                   // ExperienceMultiplierParamPerUnitComboMultiplier
    *(float*)((char*)g_self + 0x30) = 3.0f;                  // ExperienceMultiplierParam: 6 + 1
    long** list = (long**)((char*)g_def + 0x40);             // FallbackMultipliers: first, last
    for (int n = 0; n <= 7; ++n) {
        list[0] = g_list; list[1] = g_list + n;
        for (int i = 0; i < 7; ++i) {
            g_answer = g_list[i];
            if (row(g_self) != (i < n ? i : n)) bad = 10 * n + i + 1;
            if (g_asked != 7) bad = 200;
        }
    }
    if (bad) { printf("006d7e10_TEST FAIL %d\n", bad); return 1; }
    printf("006d7e10_TEST PASS\n");
    return 0;
}
