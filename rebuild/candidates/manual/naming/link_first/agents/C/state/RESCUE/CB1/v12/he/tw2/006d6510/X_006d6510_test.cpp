// Behaviour test for 0x006D6510 CTCHeroExperience::GetStatExperience: links the row object. The test reads each of four categories, whose points all differ.
// No class body is defined here: the function is reached through an extern "C" __fastcall name mapped by /alternatename (ecx = this, edx unused, the
//   arguments popped by the callee: the __thiscall frame); the offsets are those of Fable.exe.
#include <stdio.h>
#include <string.h>

extern "C" long __fastcall row(void* self, int edx_unused, long category);
#pragma comment(linker, "/alternatename:@row@12=?GetStatExperience@CTCHeroExperience@@QBEJW4EHeroExperienceStatCategory@@@Z")

static void W32(void* base, int off, long v) { memcpy((char*)base + off, &v, 4); }
static void WP(void* base, int off, void* p) { memcpy((char*)base + off, &p, 4); }
static long R32(void* base, int off) { long v; memcpy(&v, (char*)base + off, 4); return v; }

int main(void)
{
    int bad = 0;
    long self[24]; memset(self, 0x55, sizeof(self));
    long before[24];
    long points[4] = { 10, -20, 30, 40 };
    WP(self, 0x18, points); WP(self, 0x1c, points + 4);      // StatExperiencePoints
    memcpy(before, self, sizeof(self));
    if (row(self, 0, 0) != 10) bad = 1;
    if (row(self, 0, 1) != -20) bad = 2;
    if (row(self, 0, 2) != 30) bad = 3;
    if (row(self, 0, 3) != 40) bad = 4;
    if (memcmp(before, self, sizeof(self)) != 0 || points[1] != -20) bad = 5;     // it only reads
    if (bad) { printf("006d6510_TEST FAIL %d\n", bad); return 1; }
    printf("006d6510_TEST PASS\n");
    return 0;
}
