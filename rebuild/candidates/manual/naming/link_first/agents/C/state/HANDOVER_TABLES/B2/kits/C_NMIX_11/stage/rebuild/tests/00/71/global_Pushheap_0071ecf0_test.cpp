// Behaviour test for 0x0071ECF0: std::__push_heap of the skeletal morphs
// A value climbs from its hole to the top that is given, past parents that are smaller, and stays below an equal one.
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

extern "C" void __fastcall Function(Entry* first, int hole, int top, Entry value, long comp);
#pragma comment(linker, "/alternatename:@Function@28=??$__push_heap@PAU?$pair@VCEntry@CSkeletalMorphs@@M@std@@HU12@VCIsSkeletalMorphLowerPriorityThan@@@std@@YIXPAU?$pair@VCEntry@CSkeletalMorphs@@M@0@HHU10@VCIsSkeletalMorphLowerPriorityThan@@@Z")
int main()
{
    for (int k = 0; k < 400; ++k) {
        Entry a[20], want[20]; Put(a, 20, 9); memcpy(want, a, sizeof a); int hole = Rnd(20), top = k & 1 ? 0 : Rnd(hole + 1), h = hole; Entry v = Make(Rnd(11) - 5, 77);
        while (h > top && want[(h - 1) / 2].Priority < v.Priority) { want[h] = want[(h - 1) / 2]; h = (h - 1) / 2; } want[h] = v; Function(a, hole, top, v, 1); CHECK(Same(a, want, 20));
    }
    printf(g_fails ? "0071ecf0_TEST FAIL\n" : "0071ecf0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
