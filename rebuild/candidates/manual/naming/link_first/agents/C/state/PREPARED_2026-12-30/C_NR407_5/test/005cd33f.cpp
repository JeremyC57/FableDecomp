// Behaviour test for 0x005CD33F: CTCInventoryStats::OnCreate() -- the screen, the inventory definition, then the hero experience and hero stats of the owner
// The owner has both, one or none of the two components, with neighbours around them; what is missing leaves the member as it was.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void* g_baseTable[32]; static void* g_defTable[8]; static void* g_manager[2]; static long g_info[2][2] = { { 0x1234, -1 }, { 0x1235, -1 } };
static char g_base[2][0x40], g_def[2][0x120]; static bool g_has[2]; static int g_strings, g_looked;
struct Text { const char* Chars; unsigned long Length; };
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); Text* t = new Text; t->Chars = text; t->Length = strlen(text); *self = t; ++g_strings; return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); delete *self; *self = 0; --g_strings; }
static void* __fastcall GetInfo(void* base, void*, Text** name) { int k = base == g_base[1]; CHECK(base == g_base[k] && !strcmp((*name)->Chars, "CCreatureDef")); ++g_looked; return g_has[k] ? g_info[k] : 0; }
extern "C" void** __fastcall GetDefinition(void* manager, void*, void** result, long index) { int k = index - 0x1234; CHECK(manager == g_manager && (k == 0 || k == 1)); *result = g_def[k]; ++At<long>(g_def[k], 4); return result; }
static void __fastcall DeleteDefinition(void* d) { Log(d == g_def[0] ? "def-gone" : d == g_def[1] ? "def2-gone" : "base-gone"); }
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void SetLookup(bool has, long count)            // count: what others hold of the creature's definition; 0 = the row's own handle is the last
{
    int i; for (i = 0; i < 32; ++i) g_baseTable[i] = (void*)Wrong; for (i = 0; i < 8; ++i) g_defTable[i] = (void*)Wrong;
    g_baseTable[1] = g_defTable[1] = (void*)DeleteDefinition; g_baseTable[14] = (void*)GetInfo; memset(g_base, 0, sizeof g_base); memset(g_def, 0, sizeof g_def); g_looked = 0;
    for (i = 0; i < 2; ++i) { At<void*>(g_base[i], 0) = g_baseTable; At<long>(g_base[i], 4) = 3; At<void*>(g_base[i], 0x1C) = g_manager; At<void*>(g_def[i], 0) = g_defTable; At<long>(g_def[i], 4) = count; g_has[i] = has; }
}
#define LOOKED(times, count) CHECK(g_looked == (times) && g_strings == 0 && At<long>(g_def[0], 4) == (count) && At<long>(g_base[0], 4) == 3 && At<long>(g_base[1], 4) == 3)
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetDefinition@16")

struct Part { long Type; void* Object; };
static void SetParts(char* thing, Part* parts, int n)
{
    static Part copies[64][24]; static int calls; static unsigned long turn; int i, k = 0, left; turn = turn * 1103515245u + 12345u; left = !n || (turn >> 24) % 2 ? -1 : (int)((turn >> 16 & 0xFF) % n); ++calls; memset(thing + 0x20, 0, 36);
    if (left >= 0) {                                    // one component has its bit, but no entry in the map: Fable.exe reads the entry behind the last one then
        Part* copy = copies[calls % 64]; for (i = 0; i < n; ++i) if (i != left) copy[k++] = parts[i]; copy[k].Type = 0x7FFFFFFF; copy[k].Object = parts[left].Object; copy[k + 1].Type = copy[k + 2].Type = 0x7FFFFFFF; copy[k + 1].Object = copy[k + 2].Object = thing; for (i = 0; i < n; ++i) At<unsigned long>(thing, 0x20 + (parts[i].Type >> 5) * 4) |= 1UL << (parts[i].Type & 31); parts = copy; n = k;
    }
    for (i = 0; i < n; ++i) At<unsigned long>(thing, 0x20 + (parts[i].Type >> 5) * 4) |= 1UL << (parts[i].Type & 31); At<Part*>(thing, 0x44) = parts; At<Part*>(thing, 0x48) = parts + n; At<Part*>(thing, 0x4C) = parts + n + 2;
}

extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?OnCreate@CTCInventoryStats@@UAEXXZ")
static char g_inventory[0x160];
extern "C" { void* g_class[2]; } static char g_gui[4], g_screens[4], g_thing[0xC0]; static long g_wantDef;
extern "C" void* __fastcall GetScreens(void* gui) { CHECK(gui == g_gui); return g_screens; }
extern "C" void __fastcall RegisterScreen(void* screens, void*, void* screen) { CHECK(screens == g_screens && screen == g_inventory + 0x130); Log("register"); }
extern "C" void __fastcall SetPDef(void* self, void*, long def) { CHECK(self == g_inventory && def == g_wantDef); Log("setdef"); }
extern "C" void __fastcall BaseOnCreate(void* self) { CHECK(self == g_inventory); Log("base"); }
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_g_class")
#pragma comment(linker, "/alternatename:?GetPHeroInfoScreensManager@CPlayerGui@@QBEPAVCManager@NHeroInformationScreens@@XZ=@GetScreens@4")
#pragma comment(linker, "/alternatename:?RegisterScreen@CManager@NHeroInformationScreens@@QAEXABVCBase@2@@Z=@RegisterScreen@12")
#pragma comment(linker, "/alternatename:?SetPDef@CTCInventoryBase@NInventory@@IAEXJ@Z=@SetPDef@12")
#pragma comment(linker, "/alternatename:?OnCreate@CTCInventoryBase@NInventory@@UAEXXZ=@BaseOnCreate@4")

extern "C" bool __fastcall TestBit(const unsigned long* bits, void*, unsigned int bit) { return (bits[bit >> 5] >> (bit & 31)) & 1; }
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@TestBit@12")

int main()
{
    char stats[4], experience[4], other[4]; g_class[0] = g_gui;
    for (int round = 0; round < 32; ++round) for (int k = 0; k < 64; ++k) {
        int count = k >> 4 & 1; SetLookup(true, count); for (int i = 0; i < 0x118; i += 4) At<long>(g_def[0], 8 + i) = 1000 + i; g_wantDef = At<long>(g_def[0], 0x90); memset(g_inventory, 0x5A, sizeof g_inventory); At<void*>(g_inventory, 4) = g_thing; At<void*>(g_thing, 0x70) = g_base[0];
        Part p[5]; int n = 0; if (k & 32) { p[n].Type = 3; p[n++].Object = other; } if (k & 1) { p[n].Type = 4; p[n++].Object = stats; } if (k & 2) { p[n].Type = 5; p[n++].Object = other; } if (k & 4) { p[n].Type = 0x68; p[n++].Object = experience; } if (k & 8) { p[n].Type = 0x69; p[n++].Object = other; } SetParts(g_thing, p, n);
        char want[sizeof g_inventory]; memcpy(want, g_inventory, sizeof want); if (k & 4) At<void*>(want, 0x14C) = experience; if (k & 1) At<void*>(want, 0x150) = stats;
        Function(g_inventory); EXPECT(count ? "register setdef base " : "register setdef base def-gone "); LOOKED(1, count); CHECK(!memcmp(want, g_inventory, sizeof want));
    }
    SetLookup(true, 1); At<long>(g_base[0], 4) = 0; g_wantDef = 0; Part none[1]; SetParts(g_thing, none, 0); Function(g_inventory); EXPECT("register base-gone setdef base "); CHECK(At<long>(g_base[0], 4) == 0);
    printf(g_fails ? "005cd33f_TEST FAIL\n" : "005cd33f_TEST PASS\n");
    return g_fails ? 1 : 0;
}
