// Behaviour test for 0x005F4C45: CTCInventoryAbilities::GetAvailableAbilityDefs
// Entries with every mix of level, definition and answer of IsAbilityPotentiallyAvailable: the definitions that count are appended in order, each with a reference more.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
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

extern "C" void __fastcall Function(char* self, void*, Vec* defs);
#pragma comment(linker, "/alternatename:@Function@12=?GetAvailableAbilityDefs@CTCInventoryAbilities@@QBEXAAV?$vector@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@V?$allocator@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@std@@@Z")
struct Entry { long Level; char* Def; }; static char g_self[0x180], g_ability[8][0x40]; static int g_asked, g_yes;
extern "C" int __fastcall Available(char* self, void*, long ability) { CHECK(self == g_self && ability >= 70 && ability < 78); ++g_asked; return 0xAA00 | (g_yes >> (ability - 70) & 1); }
extern "C" void __fastcall Overflow(Vec* self, void*, char* position, char* const* x, void* tag, unsigned int n, bool atEnd) { ++g_fails; printf("no growth is needed\n"); }
#pragma comment(linker, "/alternatename:?IsAbilityPotentiallyAvailable@CTCInventoryAbilities@@QBE_NW4EHeroAbility@@@Z=@Available@12")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@V?$allocator@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@std@@IAEXPAV?$CDefPointer@$$CBVCHeroAbilityDef@@@@ABV3@ABU__false_type@2@I_N@Z=@Overflow@28")
int main()
{
    static const long level[] = { 0, -1, 3, 0, -2, 1, 5, 0 }; int i;
    for (g_yes = 0; g_yes < 256; ++g_yes) for (int n = 0; n < 9; n += 4) {
        Entry e[9]; char* out[9]; char* want[9]; int count = 0, asked = 0; for (i = 0; i < 8; ++i) { memset(g_ability[i], 0, 0x40); At<long>(g_ability[i], 4) = 3; At<long>(g_ability[i], 0x3C) = 70 + i; e[i].Level = level[i]; e[i].Def = i == 3 ? 0 : g_ability[i]; }
        for (i = 0; i < n; ++i) if (level[i] > -1 && i != 3) { ++asked; if (g_yes >> i & 1) want[count++] = g_ability[i]; }
        At<Vec>(g_self, 0x160).First = (char*)e; At<Vec>(g_self, 0x160).Last = (char*)(e + n); Vec v = { (char*)out, (char*)(out + 1), (char*)(out + 9) }; out[0] = (char*)0x77; g_asked = 0;
        Poison(); Function(g_self, 0, &v); CHECK(g_asked == asked); CHECK(v.Last == (char*)(out + 1 + count) && out[0] == (char*)0x77); for (i = 0; i < count; ++i) CHECK(out[1 + i] == want[i] && At<long>(want[i], 4) == 4);
    }
    printf(g_fails ? "005f4c45_TEST FAIL\n" : "005f4c45_TEST PASS\n");
    return g_fails ? 1 : 0;
}
