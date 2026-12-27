// Behaviour test for 0x007475C0 CTCStealth::GetAudibilityMultiplier: links the row object. The test checks all four cases: with and without the components TCI_HERO_EXPERIENCE (0x68) and TCI_HERO_STATS (4).
// No class body is defined here: the functions are reached through extern "C" __fastcall names mapped by /alternatename (ecx = this, edx unused, the
//   arguments popped by the callee: the __thiscall frame); the offsets are those of Fable.exe.
#include <stdio.h>
#include <string.h>

static long g_self[8];
static long g_thing[32];
static long g_stats[48];
static long g_experience[24];
static struct { long type; void* component; } g_list[2];
extern "C" float __fastcall sound_radius(void* self) { return self == g_experience ? 0.5f : 99.0f; }
extern "C" float __fastcall row(void* self);
#pragma comment(linker, "/alternatename:?GetSoundRadiusMultiplier@CTCHeroExperience@@QBEMXZ=@sound_radius@4")
#pragma comment(linker, "/alternatename:@row@4=?GetAudibilityMultiplier@CTCStealth@@QBEMXZ")

static float run(bool stats, bool experience)
{
    int n = 0;
    memset(g_thing, 0, sizeof g_thing);
    if (stats) { g_list[n].type = 4; g_list[n++].component = g_stats; g_thing[0x20 / 4] |= 1 << 4; }
    if (experience) { g_list[n].type = 0x68; g_list[n++].component = g_experience; g_thing[0x20 / 4 + 0x68 / 32] |= 1 << (0x68 % 32); }
    g_thing[0x44 / 4] = (long)g_list; g_thing[0x48 / 4] = (long)(g_list + n); g_thing[0x4c / 4] = (long)(g_list + 2);
    return row(g_self);
}

int main(void)
{
    int bad = 0;
    g_self[1] = (long)g_thing;                               // the parent thing
    *(float*)((char*)g_stats + 0xa8) = 10.0f;                // SoundRadiusMultiplier
    if (run(true, true) != 5.0f) bad = 1;
    if (run(true, false) != 10.0f) bad = 2;
    if (run(false, true) != 0.5f) bad = 3;
    if (run(false, false) != 1.0f) bad = 4;
    if (bad) { printf("007475c0_TEST FAIL %d\n", bad); return 1; }
    printf("007475c0_TEST PASS\n");
    return 0;
}
