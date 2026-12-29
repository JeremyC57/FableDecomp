// Behaviour test for 0x0081B910: std::__pop_heap of the texture morphs (EHeroMorphType, CTextureMorphEntry)
// The top goes to the result, the value is sifted down from the top by __adjust_heap.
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

extern "C" void __fastcall Function(Pair* first, Pair* last, Pair* result, Pair value, long less, int*);
#pragma comment(linker, "/alternatename:@Function@44=??$__pop_heap@PAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@U12@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@H@std@@YIXPAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@0@00U10@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@PAH@Z")
static Pair g_heap[16], g_want[16], g_value; static int g_length;
static void Adjust(Pair* first, int hole, int length, Pair value) { CHECK(first == g_heap && hole == 0 && length == g_length && Same(value, g_value)); for (int i = 0; i < 16; ++i) CHECK(Same(g_heap[i], g_want[i])); Log("adjust"); }
namespace std { template<class I, class D, class T, class C> void __fastcall __adjust_heap(I first, D hole, D length, T value, C) { Adjust(first, hole, length, value); } } template void __fastcall std::__adjust_heap(Pair*, int, int, Pair, Less);
int main()
{
    for (g_length = 0; g_length < 15; ++g_length) for (int result = 0; result < 16; ++result) {
        for (int i = 0; i < 16; ++i) g_heap[i] = g_want[i] = Make(Next(9), i); g_value = Make(Next(9), 99); g_want[result] = g_want[0]; Function(g_heap, g_heap + g_length, g_heap + result, g_value, 0, 0); EXPECT("adjust ");
    }
    printf(g_fails ? "0081b910_TEST FAIL\n" : "0081b910_TEST PASS\n");
    return g_fails ? 1 : 0;
}
