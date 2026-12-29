// Behaviour test for 0x0071FC20: std::__unguarded_partition of the skeletal morphs
// Entries smaller than the pivot stand before the place that comes back, greater ones behind it; pairs that stand wrong are exchanged.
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

extern "C" Entry* __fastcall Function(Entry* first, Entry* last, Entry pivot, long comp);
#pragma comment(linker, "/alternatename:@Function@24=??$__unguarded_partition@PAU?$pair@VCEntry@CSkeletalMorphs@@M@std@@U12@VCIsSkeletalMorphLowerPriorityThan@@@std@@YIPAU?$pair@VCEntry@CSkeletalMorphs@@M@0@PAU10@0U10@VCIsSkeletalMorphLowerPriorityThan@@@Z")
int main()
{
    for (int k = 0; k < 300; ++k) {
        Entry a[20], want[20]; Put(a, 20, 9); int p = Rnd(7) - 3; a[Rnd(6) + 1].Priority = (short)p; a[Rnd(6) + 10].Priority = (short)p; memcpy(want, a, sizeof a); Entry v = Make(p, 77);
        Entry *f = want + 1, *l = want + 18; for (;;) { while (f->Priority < p) ++f; --l; while (p < l->Priority) --l; if (!(f < l)) break; Entry t = *f; *f = *l; *l = t; ++f; }
        Entry* r = Function(a + 1, a + 18, v, 1); CHECK(r - a == f - want); CHECK(Same(a, want, 20)); Entry* q; for (q = a + 1; q < r; ++q) CHECK(q->Priority <= p); for (; q < a + 18; ++q) CHECK(q->Priority >= p);
    }
    printf(g_fails ? "0071fc20_TEST FAIL\n" : "0071fc20_TEST PASS\n");
    return g_fails ? 1 : 0;
}
