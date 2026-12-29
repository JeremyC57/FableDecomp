// Behaviour test for 0x0071F650: std::__adjust_heap of the skeletal morphs
// The greater child moves up to the end of the heap, also when the last one has no brother; then the value is handed to __push_heap with the old hole as its top.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned long g_seed; static int Rnd(int n) { g_seed = g_seed * 1103515245 + 12345; return (int)((g_seed >> 16) & 0x7fff) % n; }
struct Entry { long Name; short Priority; short Flags; float Weight; };                                  // 12 bytes, ordered by the signed word at +4
static Entry Make(int priority, int name) { Entry e; e.Name = name; e.Priority = (short)priority; e.Flags = (short)(name & 1); e.Weight = name * 0.5f; return e; }
static bool Same(const Entry* a, const Entry* b, int n) { return memcmp(a, b, n * sizeof(Entry)) == 0; }
static void Put(Entry* a, int n, int spread) { for (int i = 0; i < n; ++i) a[i] = Make(Rnd(spread) - spread / 2, 100 + i); }
namespace std { template<class A, class B> struct pair { A first; B second; }; }
class CSkeletalMorphs { public: class CEntry { public: long MorphName; short Priority; bool SupressesLowerMorphs; }; };
class CIsSkeletalMorphLowerPriorityThan { public: char Value; };
typedef std::pair<CSkeletalMorphs::CEntry, float> CMorph; typedef CIsSkeletalMorphLowerPriorityThan CLess;
static long Comp(const CLess& c) { return (unsigned char)c.Value; }

static const Entry* g_first; static int g_hole, g_top, g_calls; static long g_comp; static Entry g_value;
namespace std {
template<class I, class D, class T, class C> void __fastcall __push_heap(I first, D hole, D top, T value, C comp);
template<> void __fastcall __push_heap(CMorph* first, int hole, int top, CMorph value, CLess comp) { ++g_calls; g_first = (Entry*)first; g_hole = hole; g_top = top; g_value = *(Entry*)&value; g_comp = Comp(comp); }
}
extern "C" void __fastcall Function(Entry* first, int hole, int length, Entry value, long comp);
#pragma comment(linker, "/alternatename:@Function@28=??$__adjust_heap@PAU?$pair@VCEntry@CSkeletalMorphs@@M@std@@HU12@VCIsSkeletalMorphLowerPriorityThan@@@std@@YIXPAU?$pair@VCEntry@CSkeletalMorphs@@M@0@HHU10@VCIsSkeletalMorphLowerPriorityThan@@@Z")
int main()
{
    for (int k = 0; k < 400; ++k) {
        Entry a[20], want[20]; Put(a, 20, 9); memcpy(want, a, sizeof a); int length = Rnd(20) + 1, hole = Rnd(length), h = hole, c = 2 * hole + 2; Entry v = Make(3, 77); long comp = 0x1200 + k % 200; g_calls = 0;
        while (c < length) { if (want[c].Priority < want[c - 1].Priority) --c; want[h] = want[c]; h = c; c = 2 * h + 2; } if (c == length) { want[h] = want[c - 1]; h = c - 1; }
        Function(a, hole, length, v, comp); CHECK(Same(a, want, 20)); CHECK(g_calls == 1 && g_first == a && g_hole == h && g_top == hole && Same(&g_value, &v, 1) && g_comp == (comp & 0xff));
    }
    printf(g_fails ? "0071f650_TEST FAIL\n" : "0071f650_TEST PASS\n");
    return g_fails ? 1 : 0;
}
