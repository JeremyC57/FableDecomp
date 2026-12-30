// Behaviour test for 0x005F847F: std::__copy over CDefPointer<const CHeroAbilityDef>
// Pairs of old and new definitions: the same one is left alone, an old one loses a reference and goes at zero, a new one gains one, nulls on either side.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows
static void* g_freed[64]; static int g_frees, g_mallocs; static unsigned int g_size;
static char g_heap[0x20000]; static unsigned int g_used;
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on) { ++g_mallocs; g_size = size; } char* p = g_heap + g_used; g_used += (size + 23) & ~7u; CHECK(g_used < sizeof g_heap); memset(p, 0x5B, size); return p; }      // never given out twice, filled with 5Bh
extern "C" void __cdecl free(void* p) { if (g_on && g_frees < 64) g_freed[g_frees++] = p; }
static void Fresh() { g_used = 0x4000; g_frees = g_mallocs = 0; g_size = 0; }
struct Vec { char* First; char* Last; char* End; };
struct Def { void** Table; long Refs; int Index; };
static Def g_def[8]; static void* g_defTable[4];
static void __fastcall Gone(Def* d) { char b[16]; sprintf(b, "gone%d", d->Index); Log(b); }
static void Wrong() { ++g_fails; printf("wrong slot\n"); exit(1); }
static void Defs(long refs) { g_defTable[0] = g_defTable[2] = g_defTable[3] = (void*)Wrong; g_defTable[1] = (void*)Gone; for (int i = 0; i < 8; ++i) { g_def[i].Table = g_defTable; g_def[i].Refs = refs; g_def[i].Index = i; } }

extern "C" Def** __fastcall Function(Def** first, Def** last, Def** result, void* tag, int* distance);
#pragma comment(linker, "/alternatename:@Function@20=??$__copy@PBV?$CDefPointer@$$CBVCHeroAbilityDef@@@@PAV1@H@std@@YIPAV?$CDefPointer@$$CBVCHeroAbilityDef@@@@PBV1@0PAV1@ABUrandom_access_iterator_tag@0@PAH@Z")
int main()
{
    static const signed char from[] = { 0, 1, -1, 3, 4, -1 }, to[] = { 0, 2, 5, -1, 6, -1 };
    for (int n = -1; n <= 6; ++n) for (int refs = 1; refs < 3; ++refs) {
        Defs(refs); Def* a[8]; Def* b[8]; long want[8]; int i; char expect[60] = ""; for (i = 0; i < 8; ++i) { a[i] = b[i] = (Def*)0x55; want[i] = refs; }
        for (i = 0; i < 6; ++i) { a[i] = from[i] < 0 ? 0 : &g_def[from[i]]; b[i] = to[i] < 0 ? 0 : &g_def[to[i]]; }
        for (i = 0; i < n; ++i) if (from[i] != to[i]) { if (to[i] >= 0 && --want[to[i]] == 0) sprintf(expect + strlen(expect), "gone%d ", to[i]); if (from[i] >= 0) ++want[from[i]]; }
        Poison(); CHECK(Function(a, a + n, b, 0, 0) == b + (n > 0 ? n : 0)); EXPECT(expect);
        for (i = 0; i < 6; ++i) { CHECK(a[i] == (from[i] < 0 ? 0 : &g_def[from[i]])); CHECK(b[i] == (i < n ? a[i] : to[i] < 0 ? 0 : &g_def[to[i]])); } CHECK(b[6] == (Def*)0x55); for (i = 0; i < 8; ++i) CHECK(g_def[i].Refs == want[i]);
    }
    printf(g_fails ? "005f847f_TEST FAIL\n" : "005f847f_TEST PASS\n");
    return g_fails ? 1 : 0;
}
