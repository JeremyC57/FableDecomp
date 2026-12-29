// Behaviour test for 0x0071EC60: std::__unguarded_linear_insert of the skeletal morphs
// A value of each priority is put behind the entries that are not greater; nothing outside the moved part changes.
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

extern "C" void __fastcall Function(Entry* last, int unused, Entry value, long comp);
#pragma comment(linker, "/alternatename:@Function@24=??$__unguarded_linear_insert@PAU?$pair@VCEntry@CSkeletalMorphs@@M@std@@U12@VCIsSkeletalMorphLowerPriorityThan@@@std@@YIXPAU?$pair@VCEntry@CSkeletalMorphs@@M@0@U10@VCIsSkeletalMorphLowerPriorityThan@@@Z")
int main()
{
    for (int at = 1; at < 9; ++at) for (int p = -7; p <= 9; ++p) {
        Entry a[12], want[12]; int i; for (i = 0; i < 12; ++i) a[i] = Make(2 * i - 8, 100 + i); memcpy(want, a, sizeof a); Entry v = Make(p, 77);
        for (i = at; want[i - 1].Priority > p; --i) want[i] = want[i - 1]; want[i] = v; Function(a + at, 0, v, 1); CHECK(Same(a, want, 12));
    }
    printf(g_fails ? "0071ec60_TEST FAIL\n" : "0071ec60_TEST PASS\n");
    return g_fails ? 1 : 0;
}
