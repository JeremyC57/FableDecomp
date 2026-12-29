// Behaviour test for 0x0081AA50: std::__adjust_heap of the texture morphs (EHeroMorphType, CTextureMorphEntry)
// The hole goes down to the bottom along the larger children; the value is then handed to __push_heap with the old hole as top.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
class CTCHeroMorph { public: class CTextureLayer { public: long Data[5]; }; }; class CTextureMorphEntry { public: long Data[5]; }; enum EHeroMorphType { };
template<class K, class V> class CKeyPairCompareLess { }; namespace std { template<class A, class B> struct pair { A first; B second; }; }
typedef std::pair<EHeroMorphType, CTextureMorphEntry> Pair; typedef CKeyPairCompareLess<EHeroMorphType, CTextureMorphEntry> Less;         // the key and the 20 bytes that go with it; the names are those of the element types, so that the linker takes the stand-ins below
static Pair Make(long key, long mark) { Pair p; p.first = (EHeroMorphType)key; for (int i = 0; i < 5; ++i) p.second.Data[i] = (mark * 1000 + key * 10 + i) * 0x9E3779B1UL; return p; }      // no two bytes of an element alike by rule
static bool Same(const Pair& a, const Pair& b) { return !memcmp(&a, &b, sizeof a); }
static bool Whole(const Pair& p) { unsigned long number = p.second.Data[0] * 0x0E8B2F51UL; for (int i = 1; i < 5; ++i) if (p.second.Data[i] * 0x0E8B2F51UL != number + i) return false; return (long)(number % 1000) == p.first * 10; }      // 0E8B2F51h: the inverse of the factor above
static unsigned long g_seed = 1; static long Next(long range) { g_seed = g_seed * 1103515245 + 12345; return (long)((g_seed >> 16) % range); }

extern "C" void __fastcall Function(Pair* first, int hole, int length, Pair value, long less);
#pragma comment(linker, "/alternatename:@Function@40=??$__adjust_heap@PAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@HU12@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@std@@YIXPAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@0@HHU10@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@Z")
static Pair g_heap[16], g_want[16], g_value; static int g_hole, g_top;
static void Push(Pair* first, int hole, int top, Pair value) { CHECK(first == g_heap && Same(value, g_value)); g_hole = hole; g_top = top; Log("push"); }
namespace std { template<class I, class D, class T, class C> void __fastcall __push_heap(I first, D hole, D top, T value, C) { Push(first, hole, top, value); } } template void __fastcall std::__push_heap(Pair*, int, int, Pair, Less);
int main()
{
    for (int round = 0; round < 40; ++round) for (int length = 1; length < 16; ++length) for (int hole = 0; hole < length; ++hole) {
        int i; for (i = 0; i < 16; ++i) g_heap[i] = g_want[i] = Make(Next(9), i); g_value = Make(Next(9), 99);
        int at = hole; for (;;) { int right = 2 * at + 2; if (right < length) { int next = g_want[right].first < g_want[right - 1].first ? right - 1 : right; g_want[at] = g_want[next]; at = next; } else { if (right == length) { g_want[at] = g_want[right - 1]; at = right - 1; } break; } }
        Function(g_heap, hole, length, g_value, 0); EXPECT("push "); CHECK(g_hole == at && g_top == hole); for (i = 0; i < 16; ++i) CHECK(Same(g_heap[i], g_want[i]));
    }
    printf(g_fails ? "0081aa50_TEST FAIL\n" : "0081aa50_TEST PASS\n");
    return g_fails ? 1 : 0;
}
