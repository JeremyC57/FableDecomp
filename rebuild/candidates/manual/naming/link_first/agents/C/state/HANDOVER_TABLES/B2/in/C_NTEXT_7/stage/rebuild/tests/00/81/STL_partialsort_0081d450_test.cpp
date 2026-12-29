// Behaviour test for 0x0081D450: std::__partial_sort of the texture morphs (EHeroMorphType, CTextureMorphEntry)
// The smallest ones come to the front in order; only elements smaller than the top of the heap are exchanged with it.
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

extern "C" void __fastcall Function(Pair* first, Pair* middle, Pair* last, Pair*, long less);
#pragma comment(linker, "/alternatename:@Function@20=??$__partial_sort@PAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@U12@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@std@@YIXPAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@0@000V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@Z")
static Pair g_list[17], g_copy[17]; static int g_middle, g_pops, g_state;
static void MakeHeap(Pair* first, Pair* last) { CHECK(g_state == 0 && first == g_list && last == g_list + g_middle); g_state = 1; for (int i = g_middle / 2; i-- > 0;) Sift(first, i, g_middle, first[i]); }
static void Pop(Pair* first, Pair* last, Pair* result, Pair value) { CHECK(g_state == 1 && first == g_list && last == g_list + g_middle && result >= last && Same(*result, value) && value.first < first->first); ++g_pops; *result = *first; Sift(first, 0, g_middle, value); }
static void Sort(Pair* first, Pair* last) { CHECK(g_state == 1 && first == g_list && last == g_list + g_middle && IsHeap(first, g_middle)); g_state = 2; for (int n = g_middle; n > 1; --n) { Pair v = first[n - 1]; first[n - 1] = first[0]; Sift(first, 0, n - 1, v); } }
namespace std {
template<class I, class C, class T, class D> void __fastcall __make_heap(I first, I last, C, T* type, D* distance) { CHECK(!type && !distance); MakeHeap(first, last); }
template<class I, class T, class C, class D> void __fastcall __pop_heap(I first, I last, I result, T value, C, D* distance) { CHECK(!distance); Pop(first, last, result, value); }
template<class I, class C> void __fastcall sort_heap(I first, I last, C) { Sort(first, last); }
}
template void __fastcall std::__make_heap(Pair*, Pair*, Less, Pair*, int*); template void __fastcall std::__pop_heap(Pair*, Pair*, Pair*, Pair, Less, int*); template void __fastcall std::sort_heap(Pair*, Pair*, Less);
int main()
{
    for (int round = 0; round < 40; ++round) for (int n = 1; n <= 16; ++n) for (g_middle = 1; g_middle <= n; ++g_middle) {
        int i, k; for (i = 0; i < 17; ++i) g_list[i] = g_copy[i] = Make(Next(9), i); g_state = 0; Function(g_list, g_list + g_middle, g_list + n, 0, 0); CHECK(g_state == 2);
        for (i = 1; i < g_middle; ++i) CHECK(g_list[i - 1].first <= g_list[i].first); for (i = g_middle; i < n; ++i) CHECK(g_list[i].first >= g_list[g_middle - 1].first);
        for (i = 0; i < n; ++i) { int found = 0; for (k = 0; k < n; ++k) if (Same(g_list[i], g_copy[k])) ++found; CHECK(found == 1); } for (; i < 17; ++i) CHECK(Same(g_list[i], g_copy[i]));
    }
    CHECK(g_pops > 100);
    printf(g_fails ? "0081d450_TEST FAIL\n" : "0081d450_TEST PASS\n");
    return g_fails ? 1 : 0;
}
