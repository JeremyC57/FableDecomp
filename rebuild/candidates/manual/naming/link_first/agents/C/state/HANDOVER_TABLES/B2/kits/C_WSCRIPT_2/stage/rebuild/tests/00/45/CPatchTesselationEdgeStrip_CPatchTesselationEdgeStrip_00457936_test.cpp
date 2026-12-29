// Behaviour test for 0x00457936: CSpecialAbilitiesDrainLifeDef::~CSpecialAbilitiesDrainLifeDef()
// linked with the row's own object: the four vectors go in reverse order, then the base class.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static const void* g_freed[16]; static int g_frees; static bool g_watch;
extern "C" void __cdecl free(void* p) { if (g_watch && g_frees < 16) g_freed[g_frees++] = p; }               // nothing is given back, so nothing freed is read

struct SVector { void* Start; void* Finish; void* EndOfStorage; };
struct SDef { char Base[0x3C]; SVector Amount; SVector NumEffects; SVector Range; SVector ShotName; float Delay; };                                    // +0x3C +0x48 +0x54 +0x60 +0x6C
static SDef g_def; static const void* g_strings[8]; static int g_stringCount, g_bases, g_freesBefore;
extern "C" void __fastcall StringDtor(void* self) { CHECK(g_frees == 0 && g_bases == 0); if (g_stringCount < 8) g_strings[g_stringCount++] = self; }
extern "C" void __fastcall BaseDtor(void* self) { ++g_bases; CHECK(self == &g_def); g_freesBefore = g_frees; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDtor@4")
#pragma comment(linker, "/alternatename:??1CParentDefClassBase@@UAE@XZ=@BaseDtor@4")
extern "C" void __fastcall Function(SDef* self);
#pragma comment(linker, "/alternatename:@Function@4=??1CSpecialAbilitiesDrainLifeDef@@UAE@XZ")
static long g_a[4], g_b[4], g_c[4]; static void* g_s[4];
static void Set(SVector& v, void* p) { v.Start = p; v.Finish = p ? (char*)p + 8 : 0; v.EndOfStorage = p ? (char*)p + 12 : 0; }
int main()
{
    CHECK(sizeof(SDef) == 0x70);
    for (int mask = 0; mask < 16; ++mask) {
        const void* expected[4]; int n = 0;
        memset(&g_def, 0, sizeof(g_def)); g_frees = g_stringCount = g_bases = 0;
        Set(g_def.Amount, mask & 1 ? g_a : 0); Set(g_def.NumEffects, mask & 2 ? g_b : 0); Set(g_def.Range, mask & 4 ? g_c : 0); Set(g_def.ShotName, mask & 8 ? g_s : 0);
        if (mask & 8) expected[n++] = g_s; if (mask & 4) expected[n++] = g_c; if (mask & 2) expected[n++] = g_b; if (mask & 1) expected[n++] = g_a;
        g_watch = true; Function(&g_def); g_watch = false;
        CHECK(g_bases == 1 && g_frees == n && g_freesBefore == n);
        for (int i = 0; i < n && i < g_frees; ++i) CHECK(g_freed[i] == expected[i]);
        CHECK(g_stringCount == (mask & 8 ? 2 : 0) && (!(mask & 8) || (g_strings[0] == g_s && g_strings[1] == g_s + 1)));
    }
    printf(g_fails ? "00457936_TEST FAIL\n" : "CPatchTesselationEdgeStrip_00457936_TEST PASS\n");
    return g_fails ? 1 : 0;
}
