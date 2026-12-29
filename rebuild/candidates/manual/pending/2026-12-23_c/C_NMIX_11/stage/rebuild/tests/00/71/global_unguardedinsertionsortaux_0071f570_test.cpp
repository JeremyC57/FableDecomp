// Behaviour test for 0x0071F570: std::__unguarded_insertion_sort_aux of the skeletal morphs
// Runs of 0 to 14 entries behind a smallest one come out in order, equal ones in their old order, and nothing else is touched.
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

extern "C" void __fastcall Function(Entry* first, Entry* last, Entry* type, long comp);
#pragma comment(linker, "/alternatename:@Function@16=??$__unguarded_insertion_sort_aux@PAU?$pair@VCEntry@CSkeletalMorphs@@M@std@@U12@VCIsSkeletalMorphLowerPriorityThan@@@std@@YIXPAU?$pair@VCEntry@CSkeletalMorphs@@M@0@00VCIsSkeletalMorphLowerPriorityThan@@@Z")
int main()
{
    for (int k = 0; k < 150; ++k) {
        Entry a[18], want[18]; int n = k % 15, i, j; Put(a, 18, 7); a[0].Priority = -100; memcpy(want, a, sizeof a);
        for (i = 1; i <= n; ++i) { Entry v = want[i]; for (j = i; want[j - 1].Priority > v.Priority; --j) want[j] = want[j - 1]; want[j] = v; }
        Function(a + 1, a + 1 + n, 0, 1); CHECK(Same(a, want, 18));
    }
    printf(g_fails ? "0071f570_TEST FAIL\n" : "0071f570_TEST PASS\n");
    return g_fails ? 1 : 0;
}
