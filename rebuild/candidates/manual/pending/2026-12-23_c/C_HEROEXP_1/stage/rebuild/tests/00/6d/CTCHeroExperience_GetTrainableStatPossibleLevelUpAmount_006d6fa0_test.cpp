// Behaviour test for 0x006D6FA0 CTCHeroExperience::GetTrainableStatPossibleLevelUpAmount: links the row object. The experience of the category and the free points buy level after level; the rest is a fraction of the next cost; the highest level is the limit.
// No class body is defined here: the function is reached through an extern "C" __fastcall name mapped by /alternatename (ecx = this, edx unused, the
//   arguments popped by the callee: the __thiscall frame); the offsets are those of Fable.exe.
#include <stdio.h>
#include <string.h>

extern "C" long __fastcall row(void* self, int edx_unused, long stat, float* remainder);
#pragma comment(linker, "/alternatename:@row@16=?GetTrainableStatPossibleLevelUpAmount@CTCHeroExperience@@QAEJW4EHeroTrainableStatType@@AAM@Z")

static void W32(void* base, int off, long v) { memcpy((char*)base + off, &v, 4); }
static void WP(void* base, int off, void* p) { memcpy((char*)base + off, &p, 4); }
static long R32(void* base, int off) { long v; memcpy(&v, (char*)base + off, 4); return v; }

static long g_self[24], g_def[80], g_points[4], g_level[3];
static char g_tracks[3][80], g_levels[6][72];
static int run(long stat, long level, long category_points, long free_points, long expect, float expect_remainder)
{
    float remainder = -1.0f;
    g_level[stat] = level; g_points[3] = category_points; W32(g_self, 0x14, free_points);
    long got = row(g_self, 0, stat, &remainder);
    return got == expect && remainder == expect_remainder && g_points[3] == category_points && g_level[stat] == level;
}
int main(void)
{
    int bad = 0;
    WP(g_self, 0x5c, g_def); WP(g_def, 0xfc, g_tracks[0]); WP(g_def, 0x100, g_tracks[0] + sizeof(g_tracks));   // PHeroStatsDef, StatLevels
    WP(g_self, 0x18, g_points); WP(g_self, 0x1c, g_points + 4);                                                // StatExperiencePoints
    WP(g_self, 0x24, g_level); WP(g_self, 0x28, g_level + 3);                                                  // TrainableStatLevels
    for (int i = 0; i < 6; ++i) W32(g_levels[i], 0x3c, i * 100);                                               // level n costs n * 100
    W32(g_tracks[2], 0x3c, 3); WP(g_tracks[2], 0x40, g_levels[0]); WP(g_tracks[2], 0x44, g_levels[0] + sizeof(g_levels));   // category 3, six levels
    WP(g_tracks[1], 0x40, g_levels[0]); WP(g_tracks[1], 0x44, g_levels[0]);                                    // category 0, no level
    g_points[0] = 99999;
    if (!run(2, 1, 300, 50, 1, 0.5f)) bad = 1;               // 350: 200 is bought, 150 of 300 are left
    if (!run(2, 1, 500, 0, 2, 0.0f)) bad = 2;                // 200 + 300 exactly
    if (!run(2, 1, 10, 0, 0, 10.0f / 200.0f)) bad = 3;       // not even one level
    if (!run(2, 1, 100, 150, 1, 50.0f / 300.0f)) bad = 4;    // only together with the free points
    if (!run(2, 1, 100000, 0, 4, 0.0f)) bad = 5;             // the highest level is 5
    if (!run(2, 5, 100000, 0, 0, 0.0f)) bad = 6;             // is there already
    if (!run(2, 7, 0, 0, -2, 0.0f)) bad = 7;                 // above it: the difference
    if (!run(1, 0, 0, 0, 0, 0.0f)) bad = 8;                  // a track without a level
    if (bad) { printf("006d6fa0_TEST FAIL %d\n", bad); return 1; }
    printf("006d6fa0_TEST PASS\n");
    return 0;
}
