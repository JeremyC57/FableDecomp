// Behaviour test for 0x006D6850 CTCHeroExperience::GetCategoryTrainableStatIsIn: links the row object. Three stats with three categories.
// No class body is defined here: the function is reached through an extern "C" __fastcall name mapped by /alternatename (ecx = this, edx unused, the
//   arguments popped by the callee: the __thiscall frame); the offsets are those of Fable.exe.
#include <stdio.h>
#include <string.h>

extern "C" long __fastcall row(void* self, int edx_unused, long stat);
#pragma comment(linker, "/alternatename:@row@12=?GetCategoryTrainableStatIsIn@CTCHeroExperience@@QBE?AW4EHeroExperienceStatCategory@@W4EHeroTrainableStatType@@@Z")

static void W32(void* base, int off, long v) { memcpy((char*)base + off, &v, 4); }
static void WP(void* base, int off, void* p) { memcpy((char*)base + off, &p, 4); }
static long R32(void* base, int off) { long v; memcpy(&v, (char*)base + off, 4); return v; }

int main(void)
{
    int bad = 0;
    long self[24], def[80]; char tracks[3][80];
    memset(self, 0, sizeof(self)); memset(def, 0, sizeof(def)); memset(tracks, 0, sizeof(tracks));
    WP(self, 0x5c, def); WP(def, 0xfc, tracks[0]); WP(def, 0x100, tracks[0] + sizeof(tracks));     // PHeroStatsDef, StatLevels
    W32(tracks[0], 0x3c, 3); W32(tracks[1], 0x3c, 1); W32(tracks[2], 0x3c, 2);                     // ExperienceStat
    if (row(self, 0, 0) != 3) bad = 1;
    if (row(self, 0, 1) != 1) bad = 2;
    if (row(self, 0, 2) != 2) bad = 3;
    if (bad) { printf("CATEGORY_LOOKUP FAIL %d\n", bad); return 1; }
    printf("CATEGORY_LOOKUP_OK\n");
    return 0;
}
