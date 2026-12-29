// Behaviour test for 0x0081C670: std::sort_heap of the texture morphs (EHeroMorphType, CTextureMorphEntry)
// Every heap comes out sorted, with every element once and nothing else touched.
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
static void Sift(Pair* first, int hole, int length, Pair value)                // the heap step that the function leaves to another one
{
    for (;;) { int child = 2 * hole + 1; if (child >= length) break; if (child + 1 < length && first[child].first < first[child + 1].first) ++child; if (!(value.first < first[child].first)) break; first[hole] = first[child]; hole = child; }
    first[hole] = value;
}
static bool IsHeap(const Pair* p, int n) { for (int i = 1; i < n; ++i) if (p[(i - 1) / 2].first < p[i].first) return false; return true; }

extern "C" void __fastcall Function(Pair* first, Pair* last, long less);
#pragma comment(linker, "/alternatename:@Function@12=??$sort_heap@PAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@std@@YIXPAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@0@0V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@Z")
static Pair g_heap[17], g_copy[17]; static int g_left;
static void Adjust(Pair* first, int hole, int length, Pair value) { CHECK(first == g_heap + 1 && hole == 0 && length == --g_left && Whole(value)); Sift(first, hole, length, value); }
namespace std { template<class I, class D, class T, class C> void __fastcall __adjust_heap(I first, D hole, D length, T value, C) { Adjust(first, hole, length, value); } } template void __fastcall std::__adjust_heap(Pair*, int, int, Pair, Less);
int main()
{
    for (int round = 0; round < 40; ++round) for (int n = 0; n <= 15; ++n) {
        int i, k; for (i = 0; i < 17; ++i) g_heap[i] = Make(Next(9), i); for (i = n / 2; i-- > 0;) Sift(g_heap + 1, i, n, g_heap[1 + i]); CHECK(IsHeap(g_heap + 1, n)); memcpy(g_copy, g_heap, sizeof g_heap); g_left = n;
        Function(g_heap + 1, g_heap + 1 + n, 0); CHECK(g_left == (n > 1 ? 1 : n));
        for (i = 1; i < n; ++i) CHECK(g_heap[i].first <= g_heap[i + 1].first); for (i = 1; i <= n; ++i) { int found = 0; for (k = 1; k <= n; ++k) if (Same(g_heap[i], g_copy[k])) ++found; CHECK(found == 1); }
        CHECK(Same(g_heap[0], g_copy[0])); for (i = n + 1; i < 17; ++i) CHECK(Same(g_heap[i], g_copy[i]));
    }
    printf(g_fails ? "0081c670_TEST FAIL\n" : "0081c670_TEST PASS\n");
    return g_fails ? 1 : 0;
}
