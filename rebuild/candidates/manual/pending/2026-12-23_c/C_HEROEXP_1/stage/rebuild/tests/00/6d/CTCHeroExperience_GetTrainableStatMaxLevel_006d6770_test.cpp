// Behaviour test for 0x006D6770 CTCHeroExperience::GetTrainableStatMaxLevel: links the row object. Tracks with six levels, one level and none.
// No class body is defined here: the function is reached through an extern "C" __fastcall name mapped by /alternatename (ecx = this, edx unused, the
//   arguments popped by the callee: the __thiscall frame); the offsets are those of Fable.exe.
#include <stdio.h>
#include <string.h>

extern "C" long __fastcall row(void* self, int edx_unused, long stat);
#pragma comment(linker, "/alternatename:@row@12=?GetTrainableStatMaxLevel@CTCHeroExperience@@QBEJW4EHeroTrainableStatType@@@Z")

static void W32(void* base, int off, long v) { memcpy((char*)base + off, &v, 4); }
static void WP(void* base, int off, void* p) { memcpy((char*)base + off, &p, 4); }
static long R32(void* base, int off) { long v; memcpy(&v, (char*)base + off, 4); return v; }

int main(void)
{
    int bad = 0;
    long self[24], def[80]; char tracks[3][80], levels[6 * 72];
    memset(self, 0, sizeof(self)); memset(def, 0, sizeof(def)); memset(tracks, 0, sizeof(tracks)); memset(levels, 0, sizeof(levels));
    WP(self, 0x5c, def); WP(def, 0xfc, tracks[0]); WP(def, 0x100, tracks[0] + sizeof(tracks));     // PHeroStatsDef, StatLevels
    WP(tracks[0], 0x40, levels); WP(tracks[0], 0x44, levels + 6 * 72);                             // Abilities
    WP(tracks[1], 0x40, levels); WP(tracks[1], 0x44, levels + 72);
    WP(tracks[2], 0x40, levels); WP(tracks[2], 0x44, levels);
    if (row(self, 0, 0) != 5) bad = 1;
    if (row(self, 0, 1) != 0) bad = 2;
    if (row(self, 0, 2) != 0) bad = 3;                       // no level: not -1
    if (bad) { printf("006d6770_TEST FAIL %d\n", bad); return 1; }
    printf("006d6770_TEST PASS\n");
    return 0;
}
