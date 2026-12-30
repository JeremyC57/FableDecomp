// Behaviour test for 0x00602E30: CTCInventoryMap::OnCreate() -- the screen, the inventory definition, two map handles, three empty handle arrays, the number of regions but one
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


extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?OnCreate@CTCInventoryMap@@UAEXXZ")
static char g_inventory[0x260];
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

extern "C" void __fastcall Resize(char* vector, void*, unsigned int count) { char s[40]; sprintf(s, "resize-%X-%u", vector - g_inventory, count); Log(s); }
extern "C" void* __fastcall Erase(char* vector, void*, void* first, void* last) { char s[40]; sprintf(s, "erase-%X", vector - g_inventory); Log(s); CHECK(first == At<void*>(vector, 0) && last == At<void*>(vector, 4)); return first; }
static char g_map[4]; static void* g_worldTable[32]; static void* g_world[2] = { g_worldTable, 0 }; static long g_regions;
extern "C" void* __fastcall PeekWorld(void* self) { CHECK(self == g_inventory); Log("world"); return g_world; }
static void* __fastcall PeekWorldMap(void* self) { CHECK(self == g_world); Log("map"); return g_map; }
extern "C" long __fastcall GetRegionCount(void* self) { CHECK(self == g_map); Log("count"); return g_regions; }
#pragma comment(linker, "/alternatename:?resize@?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@QAEXI@Z=@Resize@12")
#pragma comment(linker, "/alternatename:?erase@?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@QAEPAVCEnginePrimitiveHandle@@PAV3@0@Z=@Erase@16")
#pragma comment(linker, "/alternatename:?PeekWorld@CTCBase@@IBEABVCWorld@@XZ=@PeekWorld@4")
#pragma comment(linker, "/alternatename:?GetRegionCount@CWorldMap@@QBEJXZ=@GetRegionCount@4")

int main()
{
    g_class[0] = g_gui;
    for (int k = 0; k < 8; ++k) {
        int count = k & 1; bool baseLast = (k & 2) != 0; SetLookup(true, count); if (baseLast) At<long>(g_base[0], 4) = 0;
        for (int i = 0; i < 0x118; i += 4) At<long>(g_def[0], 8 + i) = 1000 + i; g_wantDef = At<long>(g_def[0], 0x8C);
        memset(g_inventory, k & 4 ? 0x5A : 0xA5, sizeof g_inventory); At<void*>(g_inventory, 4) = g_thing; At<void*>(g_thing, 0x70) = g_base[0];
        for (int t = 0; t < 32; ++t) g_worldTable[t] = (void*)Wrong; g_worldTable[13] = (void*)PeekWorldMap; g_regions = 7 + k;
        for (int v = 0x1AC; v < 0x1DC; v += 4) At<long>(g_inventory, v) = 0x7000 + v * 16;
        char want[sizeof g_inventory]; memcpy(want, g_inventory, sizeof want);
        At<long>(want, 0x23C) = g_regions - 1;
        char steps[400]; sprintf(steps, "register %ssetdef base resize-1AC-2 erase-1B8 erase-1C4 erase-1D0 world map count %s", baseLast ? "base-gone " : "", count ? "" : "def-gone ");
        Function(g_inventory); EXPECT(steps); CHECK(!memcmp(want, g_inventory, sizeof want));
        CHECK(g_looked == 1 && g_strings == 0 && At<long>(g_def[0], 4) == count && At<long>(g_base[0], 4) == (baseLast ? 0 : 3));
    }
    printf(g_fails ? "00602e30_TEST FAIL\n" : "00602e30_TEST PASS\n");
    return g_fails ? 1 : 0;
}
