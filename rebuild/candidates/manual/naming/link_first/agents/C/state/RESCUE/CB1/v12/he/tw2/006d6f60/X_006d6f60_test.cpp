// Behaviour test for 0x006D6F60 CTCHeroExperience::SpendExperience(EHeroTrainableStatType, long): links the row object. The points go from the category that the definition gives for the stat; what is missing comes from the free points.
// No class body is defined here: the function is reached through an extern "C" __fastcall name mapped by /alternatename (ecx = this, edx unused, the
//   arguments popped by the callee: the __thiscall frame); the offsets are those of Fable.exe.
#include <stdio.h>
#include <string.h>

extern "C" void __fastcall row(void* self, int edx_unused, long stat, long amount);
#pragma comment(linker, "/alternatename:@row@16=?SpendExperience@CTCHeroExperience@@QAEXW4EHeroTrainableStatType@@J@Z")

static void W32(void* base, int off, long v) { memcpy((char*)base + off, &v, 4); }
static void WP(void* base, int off, void* p) { memcpy((char*)base + off, &p, 4); }
static long R32(void* base, int off) { long v; memcpy(&v, (char*)base + off, 4); return v; }

int main(void)
{
    int bad = 0;
    long self[24], def[80]; char tracks[3][80]; long points[4] = { 100, 200, 300, 400 };
    memset(self, 0, sizeof(self)); memset(def, 0, sizeof(def)); memset(tracks, 0, sizeof(tracks));
    WP(self, 0x5c, def); WP(def, 0xfc, tracks[0]); WP(def, 0x100, tracks[0] + sizeof(tracks));     // PHeroStatsDef, StatLevels
    W32(tracks[0], 0x3c, 3); W32(tracks[1], 0x3c, 1); W32(tracks[2], 0x3c, 2);                     // ExperienceStat
    WP(self, 0x18, points); WP(self, 0x1c, points + 4); W32(self, 0x14, 1000);                     // StatExperiencePoints, ExperiencePointsAvailableToSpend
    row(self, 0, 0, 150);                                    // stat 0 pays from category 3
    if (points[3] != 250 || points[0] != 100 || R32(self, 0x14) != 1000) bad = 1;
    row(self, 0, 1, 200);                                    // exactly spent
    if (points[1] != 0 || R32(self, 0x14) != 1000) bad = 2;
    row(self, 0, 2, 340);                                    // 40 too few
    if (points[2] != 0 || R32(self, 0x14) != 960) bad = 3;
    if (points[0] != 100 || points[3] != 250) bad = 4;
    if (bad) { printf("006d6f60_TEST FAIL %d\n", bad); return 1; }
    printf("006d6f60_TEST PASS\n");
    return 0;
}
