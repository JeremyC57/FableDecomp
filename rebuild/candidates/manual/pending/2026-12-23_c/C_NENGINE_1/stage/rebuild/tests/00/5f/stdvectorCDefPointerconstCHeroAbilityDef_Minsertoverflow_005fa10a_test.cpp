// Behaviour test for 0x005FA10A: std::vector<CDefPointer<const CHeroAbilityDef> >::_M_insert_overflow
// A new block of twice the size, or of the size and the new elements; prefix, n copies of x and, unless appending, the suffix; each pointer gains a reference; the old block is cleared before the new one goes in.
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

extern "C" void __fastcall Function(Vec* self, void*, Def** position, Def* const* x, void* tag, unsigned int n, bool atEnd);
#pragma comment(linker, "/alternatename:@Function@28=?_M_insert_overflow@?$vector@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@V?$allocator@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@std@@IAEXPAV?$CDefPointer@$$CBVCHeroAbilityDef@@@@ABV3@ABU__false_type@2@I_N@Z")
static Vec g_before; extern "C" void __fastcall Clear(Vec* self) { Log("clear"); CHECK(!memcmp(self, &g_before, sizeof g_before)); }
#pragma comment(linker, "/alternatename:?_M_clear@?$vector@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@V?$allocator@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@std@@IAEXXZ=@Clear@4")
int main()
{
    for (int have = 0; have <= 4; ++have) for (int at = 0; at <= have; ++at) for (int n = 0; n <= 5; ++n) for (int end = 0; end < 2; ++end) for (int none = 0; none < 2; ++none) {
        Defs(3); Def* a[4]; int i; for (i = 0; i < 4; ++i) a[i] = i == 2 ? 0 : &g_def[i]; Def* x = none ? 0 : &g_def[7]; Vec v = { (char*)a, (char*)(a + have), (char*)(a + have) }; g_before = v; Fresh(); int room = have + (have > n ? have : n);
        Poison(); Function(&v, 0, a + at, &x, 0, n, end != 0); EXPECT("clear "); CHECK(g_mallocs == (room != 0) && g_size == 4u * room && g_frees == 0);
        int count = at + n + (end ? 0 : have - at); CHECK(v.Last == v.First + 4 * count && v.End == v.First + 4 * room); CHECK(room ? v.First == g_heap + 0x4000 : v.First == 0);
        Def** p = (Def**)v.First; for (i = 0; i < at; ++i) CHECK(p[i] == a[i]); for (i = 0; i < n; ++i) CHECK(p[at + i] == x); if (!end) for (i = at; i < have; ++i) CHECK(p[n + i] == a[i]);
        for (i = 0; i < 4; ++i) CHECK(g_def[i].Refs == (i != 2 && i < have && (i < at || !end) ? 4 : 3)); CHECK(g_def[7].Refs == (none ? 3 : 3 + n));
    }
    printf(g_fails ? "005fa10a_TEST FAIL\n" : "005fa10a_TEST PASS\n");
    return g_fails ? 1 : 0;
}
