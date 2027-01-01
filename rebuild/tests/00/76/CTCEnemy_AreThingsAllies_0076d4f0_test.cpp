// Behaviour test for 0x0076D4F0, CTCEnemy::AreThingsAllies: both things are resolved by CalculateEnemyTC (told whether the other one is of type 2), and they are allies when each one's live component calls the other's thing an ally. Runs the row's object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(const void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
struct Part { int Base[3]; unsigned char Off; char Rest[3]; }; struct Thing { int Base[4]; unsigned char Type; char Rest[3]; }; static Thing g_thing[2], g_owner[2]; static Part g_part[2]; static int g_found[2], g_moved[2], g_ally[2], g_asked[2], g_calls;
extern "C" void __fastcall Calculate(const Thing* thing, const Part** part, const Thing** owner, bool other) { int k = thing == &g_thing[1]; CHECK((k || thing == &g_thing[0]) && *owner == thing && *part == 0 && other == (g_thing[!k].Type == 2)); ++g_calls; *part = g_found[k] ? &g_part[k] : 0; if (g_moved[k]) *owner = &g_owner[k]; }
#pragma comment(linker, "/alternatename:?CalculateEnemyTC@CTCEnemy@@CI_NABVCThing@@PAPBV1@AAPBV2@_N@Z=@Calculate@16")
extern "C" int __fastcall IsAllyOf(const Part* part, void*, const Thing* thing) { int k = part == &g_part[1]; CHECK((k || part == &g_part[0]) && thing == (g_moved[!k] ? &g_owner[!k] : &g_thing[!k])); ++g_asked[k]; return g_ally[k] | 0x5A00; }
#pragma comment(linker, "/alternatename:?IsAllyOf@CTCEnemy@@ABE_NABVCThing@@@Z=@IsAllyOf@12")
extern "C" int __fastcall Function(const Thing* a, const Thing* b);
#pragma comment(linker, "/alternatename:@Function@8=?AreThingsAllies@CTCEnemy@@SI_NABVCThing@@0@Z")
int main()
{
    for (int turn = 0; turn < 4096; ++turn) {
        for (int k = 0; k < 2; ++k) { int s = turn >> (6 * k); g_found[k] = (s & 3) != 0; g_part[k].Off = (s & 12) == 12; g_moved[k] = s >> 4 & 1; g_ally[k] = s >> 5 & 1; g_thing[k].Type = (unsigned char)Random(4); g_asked[k] = 0; } g_calls = 0;
        bool live = g_found[0] && g_found[1] && !g_part[0].Off && !g_part[1].Off; int got = Function(&g_thing[0], &g_thing[1]) & 0xFF;
        CHECK(got == (live && g_ally[0] && g_ally[1]) && g_calls == 2 && g_asked[0] == live && g_asked[1] == live);
    }
    printf(g_fails ? "0076d4f0_TEST FAIL\n" : "0076d4f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
