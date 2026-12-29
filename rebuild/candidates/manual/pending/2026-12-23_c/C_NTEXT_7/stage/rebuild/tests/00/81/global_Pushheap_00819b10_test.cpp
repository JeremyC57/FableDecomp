// Behaviour test for 0x00819B10: std::__push_heap of the texture morphs (EHeroMorphType, CTextureMorphEntry)
// Against the step written out below, for every hole and top.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
class CTCHeroMorph { public: class CTextureLayer { public: long Data[5]; }; }; class CTextureMorphEntry { public: long Data[5]; }; enum EHeroMorphType { };
template<class K, class V> class CKeyPairCompareLess { }; namespace std { template<class A, class B> struct pair { A first; B second; }; }
typedef std::pair<EHeroMorphType, CTextureMorphEntry> Pair; typedef CKeyPairCompareLess<EHeroMorphType, CTextureMorphEntry> Less;         // the key and the 20 bytes that go with it; the names are those of the element types, so that the linker takes the stand-ins below
static Pair Make(long key, long mark) { Pair p; p.first = (EHeroMorphType)key; for (int i = 0; i < 5; ++i) p.second.Data[i] = (mark * 1000 + key * 10 + i) * 0x9E3779B1UL; return p; }      // no two bytes of an element alike by rule
static bool Same(const Pair& a, const Pair& b) { return !memcmp(&a, &b, sizeof a); }
static bool Whole(const Pair& p) { unsigned long number = p.second.Data[0] * 0x0E8B2F51UL; for (int i = 1; i < 5; ++i) if (p.second.Data[i] * 0x0E8B2F51UL != number + i) return false; return (long)(number % 1000) == p.first * 10; }      // 0E8B2F51h: the inverse of the factor above
static unsigned long g_seed = 1; static long Next(long range) { g_seed = g_seed * 1103515245 + 12345; return (long)((g_seed >> 16) % range); }

extern "C" void __fastcall Function(Pair* first, int hole, int top, Pair value, long less);
#pragma comment(linker, "/alternatename:@Function@40=??$__push_heap@PAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@HU12@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@std@@YIXPAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@0@HHU10@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@Z")
static Pair g_heap[16], g_want[16];

int main()
{
    for (int round = 0; round < 40; ++round) for (int hole = 0; hole < 15; ++hole) for (int top = 0; top <= hole; ++top) {
        int i; for (i = 0; i < 16; ++i) g_heap[i] = g_want[i] = Make(Next(9), i); Pair value = Make(Next(9), 99);
        int at = hole; while (at > top && g_want[(at - 1) / 2].first < value.first) { g_want[at] = g_want[(at - 1) / 2]; at = (at - 1) / 2; } g_want[at] = value;      // up to `top`, past every smaller parent
        Function(g_heap, hole, top, value, 0); for (i = 0; i < 16; ++i) CHECK(Same(g_heap[i], g_want[i]));
    }
    printf(g_fails ? "00819b10_TEST FAIL\n" : "00819b10_TEST PASS\n");
    return g_fails ? 1 : 0;
}
