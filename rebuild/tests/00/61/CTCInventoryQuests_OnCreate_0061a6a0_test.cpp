// Behaviour test for 0x0061A6A0: CTCInventoryQuests::OnCreate() -- the screen, the inventory definition, 4 select primitives, 6 quest card items with their texts
// Every item gets its index and its text; each string that is made is freed again.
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
#pragma comment(linker, "/alternatename:@Function@4=?OnCreate@CTCInventoryQuests@@UAEXXZ")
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

extern "C" { long g_index = 77, g_count = 77; } static const wchar_t* const g_names[6] = { L"Description", L"Picture", L"Trophy", L"Location", L"Rewards", L"Prerequisites" }; static char g_items[6 * 8]; static int g_wide;
extern "C" void* __fastcall WideEmpty(const wchar_t** self) { *self = 0; ++g_wide; return self; }
extern "C" void* __fastcall WideText(const wchar_t** self, void*, const wchar_t* text) { *self = text; ++g_wide; return self; }
extern "C" void __fastcall WideFree(const wchar_t** self) { --g_wide; *self = L"freed"; }
extern "C" void* __fastcall WideAssign(const wchar_t** self, void*, const wchar_t* const* other) { *self = *other; return self; }
extern "C" void __fastcall ResizePrimitives(void* v, void*, unsigned int n) { CHECK(v == g_inventory + 0x134 && n == 4); Log("primitives"); }
extern "C" void __fastcall ResizeItems(void* v, void*, unsigned int n) { CHECK(v == g_inventory + 0x140 && n == 6); At<void*>(v, 0) = g_items; At<void*>(v, 4) = g_items + sizeof g_items; Log("items"); }
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@WideEmpty@4")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=@WideText@12")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@WideFree@4")
#pragma comment(linker, "/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=@WideAssign@12")
#pragma comment(linker, "/alternatename:?resize@?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@QAEXI@Z=@ResizePrimitives@12")
#pragma comment(linker, "/alternatename:?resize@?$vector@VCQuestCardItem@@V?$allocator@VCQuestCardItem@@@std@@@std@@QAEXI@Z=@ResizeItems@12")
#pragma comment(linker, "/alternatename:?g_testQuestIndex@@3JA=_g_index")
#pragma comment(linker, "/alternatename:?g_testQuestCount@@3JA=_g_count")
int main()
{
    g_class[0] = g_gui;
    for (int count = 0; count < 3; ++count) {
        SetLookup(true, count); int i; for (i = 0; i < 0x118; i += 4) At<long>(g_def[0], 8 + i) = 1000 + i; g_wantDef = At<long>(g_def[0], 0xA4); memset(g_inventory, 0x5A, sizeof g_inventory); memset(g_items, 0, sizeof g_items); g_index = g_count = 77; At<void*>(g_inventory, 4) = g_thing; At<void*>(g_thing, 0x70) = g_base[0];
        Function(g_inventory); EXPECT(count ? "register setdef base primitives items " : "register setdef base primitives items def-gone "); LOOKED(1, count); CHECK(g_wide == 0 && g_index == 0 && g_count == 6 && At<long>(g_inventory, 0x150) == 0 && At<long>(g_inventory, 0x154) == 0x5A5A5A5A);
        for (i = 0; i < 6; ++i) CHECK(At<long>(g_items, 8 * i) == i && At<const wchar_t*>(g_items, 8 * i + 4) && !wcscmp(At<const wchar_t*>(g_items, 8 * i + 4), g_names[i]));
    }
    SetLookup(true, 1); At<long>(g_base[0], 4) = 0; g_wantDef = 0; Function(g_inventory); EXPECT("register base-gone setdef base primitives items "); CHECK(At<long>(g_base[0], 4) == 0);
    printf(g_fails ? "0061a6a0_TEST FAIL\n" : "0061a6a0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
