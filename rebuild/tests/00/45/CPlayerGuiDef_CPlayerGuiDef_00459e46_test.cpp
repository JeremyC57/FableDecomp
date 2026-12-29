// Behaviour test for 0x00459E46 ~CPlayerGuiDef, linked with the row's own object: every member that has a destructor ends once, in the reverse order of the class, at its
// place in the object; the vectors of plain values give back their storage, when there is some; the base class ends last.
#pragma comment(linker, "/alternatename:@Row@8=??1CPlayerGuiDef@@UAE@XZ")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringEnd@8")
#pragma comment(linker, "/alternatename:??1?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAE@XZ=@StringsEnd@8")
#pragma comment(linker, "/alternatename:??1?$vector@VCQuickAccessItemButtonGuiDef@@V?$allocator@VCQuickAccessItemButtonGuiDef@@@std@@@std@@QAE@XZ=@QuickItemsEnd@8")
#pragma comment(linker, "/alternatename:??1?$vector@VCAbilityButtonGuiDef@@V?$allocator@VCAbilityButtonGuiDef@@@std@@@std@@QAE@XZ=@AbilitiesEnd@8")
#pragma comment(linker, "/alternatename:??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAE@XZ=@LongMapEnd@8")
#pragma comment(linker, "/alternatename:??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@@std@@QAE@XZ=@ActionMapEnd@8")
#pragma comment(linker, "/alternatename:??1CParentDefClassBase@@UAE@XZ=@BaseEnd@8")
#include <stdio.h>
#include <string.h>
struct SEnd { char What; unsigned int At; };
static const SEnd g_expected[] = {                                          // S string, V strings, Q quick items, A abilities, L map to long, G map to EGameAction, F plain values
    { 'S', 0xa94 }, { 'F', 0xa40 }, { 'F', 0xa24 }, { 'F', 0x9ac }, { 'F', 0x9a0 }, { 'F', 0x958 }, { 'L', 0x94c }, { 'G', 0x940 },
    { 'L', 0x934 }, { 'F', 0x928 }, { 'V', 0x91c }, { 'V', 0x910 }, { 'S', 0x8f8 }, { 'F', 0x8b4 }, { 'F', 0x8a8 }, { 'F', 0x89c },
    { 'F', 0x890 }, { 'F', 0x884 }, { 'F', 0x878 }, { 'F', 0x86c }, { 'F', 0x82c }, { 'A', 0x808 }, { 'A', 0x7fc }, { 'Q', 0x734 },
    { 'Q', 0x728 }, { 'F', 0x708 }, { 'S', 0x644 }, { 'S', 0x5ec }, { 'S', 0x5e8 }, { 'S', 0x5d4 }, { 'F', 0x558 }, { 'F', 0x54c },
    { 'F', 0x540 }, { 'S', 0x4e0 }, { 'F', 0x45c }, { 'F', 0x450 }, { 'F', 0x444 }, { 'F', 0x3a0 }, { 'F', 0x394 }, { 'F', 0x384 },
    { 'F', 0x35c }, { 'F', 0x1a4 }, { 'F', 0x198 }, { 'F', 0x18c }, { 'F', 0x150 },
    { 'B', 0 } };
static const int g_total = sizeof(g_expected) / sizeof(g_expected[0]);
static unsigned int g_object[0xab4 / 4 + 4]; static SEnd g_log[100]; static int g_n = 0; static bool g_on = false;
static void Log(char what, unsigned int at) { if (g_n < 100) { g_log[g_n].What = what; g_log[g_n].At = at; } ++g_n; }
static unsigned int At(void* p) { return (unsigned int)((char*)p - (char*)g_object); }
extern "C" void __cdecl free(void* p) { if (g_on) Log('F', (unsigned int)p - 0x10000); }                    // each word of the object holds 0x10000 and its own place
extern "C" void __fastcall StringEnd(void* p, int) { Log('S', At(p)); }                                     // 0x0099EAE0
extern "C" void __fastcall StringsEnd(void* p, int) { Log('V', At(p)); }                                    // 0x00414EA0
extern "C" void __fastcall QuickItemsEnd(void* p, int) { Log('Q', At(p)); }                                 // 0x004532C3
extern "C" void __fastcall AbilitiesEnd(void* p, int) { Log('A', At(p)); }                                  // 0x004532E6
extern "C" void __fastcall LongMapEnd(void* p, int) { Log('L', At(p)); }                                    // 0x004302CD
extern "C" void __fastcall ActionMapEnd(void* p, int) { Log('G', At(p)); }                                  // 0x004543C6
extern "C" void __fastcall BaseEnd(void* p, int) { Log('B', At(p)); }                                       // 0x00430300
extern "C" void __fastcall Row(void* self, int);
static int Compare(bool storage)
{
    int at = 0;
    for (int i = 0; i < g_total; ++i) {
        if (!storage && g_expected[i].What == 'F') continue;
        if (at >= g_n || g_log[at].What != g_expected[i].What || g_log[at].At != g_expected[i].At) { printf("FAIL call %d is %c %x, not %c %x\n", at, g_log[at].What, g_log[at].At, g_expected[i].What, g_expected[i].At); return 0; }
        ++at;
    }
    if (at != g_n) printf("FAIL %d calls, not %d\n", g_n, at);
    return at == g_n;
}
int main()
{
    for (unsigned int i = 0; i < sizeof(g_object) / 4; ++i) g_object[i] = 0x10000 + i * 4;
    g_on = true; Row(g_object, 0); g_on = false;
    if (!Compare(true)) return 1;
    memset(g_object, 0, sizeof(g_object)); g_n = 0;                         // no storage: nothing to give back
    g_on = true; Row(g_object, 0); g_on = false;
    if (!Compare(false)) return 1;
    int i, k;                                                               // only the first word of a vector counts, not the two behind it
    for (i = 0; i < (int)(sizeof(g_object) / 4); ++i) g_object[i] = 0x10000 + i * 4;
    for (i = 0; i < g_total; ++i) if (g_expected[i].What == 'F') g_object[g_expected[i].At / 4] = 0;
    g_n = 0; g_on = true; Row(g_object, 0); g_on = false;
    if (!Compare(false)) return 1;
    for (i = 0; i < g_total; ++i) if (g_expected[i].What == 'F') { g_object[g_expected[i].At / 4] = 0x10000 + g_expected[i].At; for (k = 1; k < 3; ++k) g_object[g_expected[i].At / 4 + k] = 0; }
    g_n = 0; g_on = true; Row(g_object, 0); g_on = false;
    if (!Compare(true)) return 1;
    printf("00459e46_TEST PASS\n");
    return 0;
}
