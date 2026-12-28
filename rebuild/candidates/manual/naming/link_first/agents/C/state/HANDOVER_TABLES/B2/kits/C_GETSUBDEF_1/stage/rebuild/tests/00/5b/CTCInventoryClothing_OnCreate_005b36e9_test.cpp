// Behaviour test for 0x005B36E9: CTCInventoryClothing::OnCreate() -- the screen, the inventory definition, then every starting item is made at the owner and put in
// 0 to 4 starting items, some without a thing and some that are no inventory item; the clothing inventory of the creature definition is taken, with and without other holders of it.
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
        Part* copy = copies[calls % 64]; for (i = 0; i < n; ++i) if (i != left) copy[k++] = parts[i]; copy[k].Type = 0x7FFFFFFF; copy[k].Object = parts[left].Object; for (i = 0; i < n; ++i) At<unsigned long>(thing, 0x20 + (parts[i].Type >> 5) * 4) |= 1UL << (parts[i].Type & 31); parts = copy; n = k;
    }
    for (i = 0; i < n; ++i) At<unsigned long>(thing, 0x20 + (parts[i].Type >> 5) * 4) |= 1UL << (parts[i].Type & 31); At<Part*>(thing, 0x44) = parts; At<Part*>(thing, 0x48) = parts + n; At<Part*>(thing, 0x4C) = parts + n;
}

extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?OnCreate@CTCInventoryClothing@@UAEXXZ")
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

static char g_placement[0x20], g_things[4][0xC0], g_items[4][0x40]; static Part g_parts[4][3]; static long g_list[4] = { 71, 72, 73, 74 }; static long* g_vector[3]; static int g_kind[4];
extern "C" const void* __fastcall GetPos(const void* thing) { CHECK(thing == g_thing); return g_placement + 0xC; }
extern "C" char* __fastcall Create(long def, const void* pos) { int i = def - 71; CHECK(i >= 0 && i < 4 && pos == g_placement + 0xC); Log("make"); return g_kind[i] == 1 ? 0 : g_things[i]; }
extern "C" bool __fastcall AddTo(char* item, void*, void* inventory, bool a, bool b, long c, bool d, bool e) { int i; for (i = 0; i < 4 && item != g_items[i]; ++i); CHECK(i < 4 && item[0x20] == 1 && inventory == g_inventory && !a && b && c == 0 && d && !e); Log("add"); return true; }
static long** __fastcall GetStartingItems(void* self) { CHECK(self == g_inventory); Log("list"); return g_vector; }
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@GetPos@4")
#pragma comment(linker, "/alternatename:?Create@CTCDHeroSuit@@SIPAVCThing@@JABVC3DVector@@@Z=@Create@8")
#pragma comment(linker, "/alternatename:?AddToInventory@CTCInventoryItem@@QAE_NAAVCTCInventoryBase@NInventory@@_N1J11@Z=@AddTo@32")
int main()
{
    static void* table[96]; int i; for (i = 0; i < 96; ++i) table[i] = (void*)Wrong; table[86] = (void*)GetStartingItems; g_class[0] = g_gui;
    for (int k = 0; k < 256; ++k) for (int n = 0; n <= 4; ++n) for (int count = 0; count < 2; ++count) {
        SetLookup(true, count); for (i = 0; i < 0x118; i += 4) At<long>(g_def[0], 8 + i) = 1000 + i; g_wantDef = At<long>(g_def[0], 0x7C); memset(g_inventory, 0, sizeof g_inventory); At<void*>(g_inventory, 0) = table; At<void*>(g_inventory, 4) = g_thing;
        At<void*>(g_thing, 0x60) = g_placement; At<void*>(g_thing, 0x70) = g_base[0]; g_vector[0] = g_list; g_vector[1] = g_vector[2] = g_list + n; char want[300]; strcpy(want, "register setdef base list ");
        for (i = 0; i < 4; ++i) {
            g_kind[i] = (k >> (2 * i)) & 3; memset(g_items[i], 0, 0x40); Part* p = g_parts[i]; int m = 0; if (g_kind[i] == 3) { p[m].Type = 0x10; p[m++].Object = g_gui; } if (g_kind[i] != 2) { p[m].Type = 0x1A; p[m++].Object = g_items[i]; } p[m].Type = 0x1B; p[m++].Object = g_screens; SetParts(g_things[i], p, m);
            if (i < n) { strcat(want, "make "); if (g_kind[i] != 1 && g_kind[i] != 2) strcat(want, "add "); }
        }
        if (!count) strcat(want, "def-gone "); Function(g_inventory); EXPECT(want); LOOKED(1, count);
        for (i = 0; i < 4; ++i) CHECK(g_items[i][0x20] == (i < n && (g_kind[i] == 0 || g_kind[i] == 3)));
    }
    SetLookup(true, 1); At<long>(g_base[0], 4) = 0; g_wantDef = 0; g_vector[1] = g_list; Function(g_inventory); EXPECT("register base-gone setdef base list "); CHECK(At<long>(g_base[0], 4) == 0);
    printf(g_fails ? "005b36e9_TEST FAIL\n" : "005b36e9_TEST PASS\n");
    return g_fails ? 1 : 0;
}
