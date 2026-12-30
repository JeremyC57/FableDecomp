// Behaviour test for 0x005FA3A5: std::vector<CDefPointer<const CHeroAbilityDef> >::push_back
// With room the pointer is stored at the end and gains a reference; a full vector hands the end, the value, 1 and "at the end" to _M_insert_overflow.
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

extern "C" void __fastcall Function(Vec* self, void*, Def* const* x);
#pragma comment(linker, "/alternatename:@Function@12=?push_back@?$vector@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@V?$allocator@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@std@@QAEXABV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@Z")
static int g_grown; static Def* const* g_x;
extern "C" void __fastcall Overflow(Vec* self, void*, char* position, Def* const* x, void* tag, unsigned int n, bool atEnd) { ++g_grown; CHECK(position == self->Last && x == g_x && tag != 0 && n == 1 && atEnd); }
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@V?$allocator@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@std@@IAEXPAV?$CDefPointer@$$CBVCHeroAbilityDef@@@@ABV3@ABU__false_type@2@I_N@Z=@Overflow@28")
int main()
{
    for (int have = 0; have < 3; ++have) for (int none = 0; none < 2; ++none) {
        Defs(3); Def* a[3] = { (Def*)0x51, (Def*)0x52, (Def*)0x53 }; Def* x = none ? 0 : &g_def[1]; g_x = &x; Vec v = { (char*)a, (char*)(a + have), (char*)(a + 2) }; g_grown = 0; Poison(); Function(&v, 0, &x);
        CHECK(g_grown == (have == 2)); CHECK(v.First == (char*)a && v.End == (char*)(a + 2) && v.Last == (char*)(a + (have < 2 ? have + 1 : 2))); for (int i = 0; i < 3; ++i) CHECK(a[i] == (i == have && have < 2 ? x : (Def*)(0x51 + i))); CHECK(g_def[1].Refs == (none || have == 2 ? 3 : 4));
    }
    printf(g_fails ? "005fa3a5_TEST FAIL\n" : "005fa3a5_TEST PASS\n");
    return g_fails ? 1 : 0;
}
