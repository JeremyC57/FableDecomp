// Behaviour test for 0x0071F710: std::__push_heap of the texture layers of the hero
// A 24-byte pair climbs from its hole to the top that is given, past parents with a smaller key; the keys are signed.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned long g_seed; static int Rnd(int n) { g_seed = g_seed * 1103515245 + 12345; return (int)((g_seed >> 16) & 0x7fff) % n; }
struct Layer { long Key; long Rest[5]; };
static Layer Make(int key, int n) { Layer e; e.Key = key; for (int i = 0; i < 5; ++i) e.Rest[i] = 10 * n + i; return e; }
extern "C" void __fastcall Function(Layer* first, int hole, int top, Layer value, long comp);
#pragma comment(linker, "/alternatename:@Function@40=??$__push_heap@PAU?$pair@JVCTextureLayer@CTCHeroMorph@@@std@@HU12@V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@@std@@YIXPAU?$pair@JVCTextureLayer@CTCHeroMorph@@@0@HHU10@V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@@Z")
int main()
{
    for (int k = 0; k < 300; ++k) {
        Layer a[20], want[20]; int i; for (i = 0; i < 20; ++i) a[i] = Make(Rnd(9) - 4, i); memcpy(want, a, sizeof a); int hole = Rnd(20), top = k & 1 ? 0 : Rnd(hole + 1), h = hole; Layer v = Make(Rnd(11) - 5, 77);
        while (h > top && want[(h - 1) / 2].Key < v.Key) { want[h] = want[(h - 1) / 2]; h = (h - 1) / 2; } want[h] = v; Function(a, hole, top, v, 1); CHECK(!memcmp(a, want, sizeof a));
    }
    printf(g_fails ? "0071f710_TEST FAIL\n" : "0071f710_TEST PASS\n");
    return g_fails ? 1 : 0;
}
