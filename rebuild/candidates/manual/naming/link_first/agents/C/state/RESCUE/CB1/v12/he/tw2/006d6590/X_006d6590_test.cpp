// Behaviour test for 0x006D6590 CTCHeroExperience::SpendExperience(EHeroExperienceStatCategory, long): links the row object. Enough points, exactly spent, overspent (the rest comes from the free points), and the other categories stay.
// No class body is defined here: the function is reached through an extern "C" __fastcall name mapped by /alternatename (ecx = this, edx unused, the
//   arguments popped by the callee: the __thiscall frame); the offsets are those of Fable.exe.
#include <stdio.h>
#include <string.h>

extern "C" void __fastcall row(void* self, int edx_unused, long category, long amount);
#pragma comment(linker, "/alternatename:@row@16=?SpendExperience@CTCHeroExperience@@QAEXW4EHeroExperienceStatCategory@@J@Z")

static void W32(void* base, int off, long v) { memcpy((char*)base + off, &v, 4); }
static void WP(void* base, int off, void* p) { memcpy((char*)base + off, &p, 4); }
static long R32(void* base, int off) { long v; memcpy(&v, (char*)base + off, 4); return v; }

static int run(long category, long points, long amount, long expect_points, long expect_free)
{
    long self[24]; memset(self, 0, sizeof(self));
    long stats[4] = { 500, 501, 502, 503 };
    stats[category] = points;
    W32(self, 0x10, 77); W32(self, 0x14, 1000);              // TotalExperiencePoints, ExperiencePointsAvailableToSpend
    WP(self, 0x18, stats); WP(self, 0x1c, stats + 4);        // StatExperiencePoints
    row(self, 0, category, amount);
    for (int i = 0; i < 4; ++i) if (stats[i] != (i == category ? expect_points : 500 + i)) return 0;
    return R32(self, 0x14) == expect_free && R32(self, 0x10) == 77;
}
int main(void)
{
    int bad = 0;
    if (!run(1, 100, 30, 70, 1000)) bad = 1;                 // enough points
    if (!run(2, 100, 100, 0, 1000)) bad = 2;                 // exactly spent
    if (!run(0, 20, 50, 0, 970)) bad = 3;                    // 30 too few: from the free points
    if (!run(3, 0, 1005, 0, -5)) bad = 4;                    // the free points are not limited
    if (bad) { printf("006d6590_TEST FAIL %d\n", bad); return 1; }
    printf("006d6590_TEST PASS\n");
    return 0;
}
