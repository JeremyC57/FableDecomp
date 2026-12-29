// Behaviour test for 0x0081B730: std::__unguarded_partition of the texture morphs (EHeroMorphType, CTextureMorphEntry)
// Smaller ones in front, larger ones behind, equal ones on both sides; against the partition written out below.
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

extern "C" Pair* __fastcall Function(Pair* first, Pair* last, Pair pivot, long less);
#pragma comment(linker, "/alternatename:@Function@36=??$__unguarded_partition@PAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@U12@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@std@@YIPAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@0@PAU10@0U10@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@Z")
static Pair g_list[20], g_want[20];
int main()
{
    for (int round = 0; round < 60; ++round) for (int n = 1; n <= 16; ++n) {
        int i; for (i = 0; i < 20; ++i) g_list[i] = g_want[i] = Make(Next(7), i); Pair pivot = g_list[2 + Next(n)];
        int a = 2, b = 2 + n; for (;;) { while (g_want[a].first < pivot.first) ++a; --b; while (pivot.first < g_want[b].first) --b; if (a >= b) break; Pair t = g_want[a]; g_want[a] = g_want[b]; g_want[b] = t; ++a; }
        CHECK(Function(g_list + 2, g_list + 2 + n, pivot, 0) == g_list + a); for (i = 0; i < 20; ++i) CHECK(Same(g_list[i], g_want[i])); for (i = 2; i < a; ++i) CHECK(g_list[i].first <= pivot.first); for (i = a; i < 2 + n; ++i) CHECK(g_list[i].first >= pivot.first);
    }
    printf(g_fails ? "0081b730_TEST FAIL\n" : "0081b730_TEST PASS\n");
    return g_fails ? 1 : 0;
}
