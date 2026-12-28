// Behaviour test for 0x005CBC36: CTCInventoryWeapons::OnItemAdded(type, a, b) -- a new weapon is taken in hand while there is no other of its kind, and the sheathed weapons are drawn again
// All answers of the weapon classes and of the two active weapons, a thing that is no weapon, other holders or none.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??$IS_THING_ALIVE@V?$CIntelligentPointer@VCThing@@@@@@YI_NABV?$CIntelligentPointer@VCThing@@@@@Z=_Unused")
static void* g_baseTable[32]; static void* g_defTable[8]; static void* g_manager[2]; static long g_info[2][2] = { { 0x1234, -1 }, { 0x1235, -1 } };
static char g_base[2][0x40], g_def[2][0x120]; static bool g_has[2]; static int g_strings, g_looked;
struct Text { const char* Chars; unsigned long Length; };
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); Text* t = new Text; t->Chars = text; t->Length = strlen(text); *self = t; ++g_strings; return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); delete *self; *self = 0; --g_strings; }
static void* __fastcall GetInfo(void* base, void*, Text** name) { int k = base == g_base[1]; CHECK(base == g_base[k] && !strcmp((*name)->Chars, "CWeaponDef")); ++g_looked; return g_has[k] ? g_info[k] : 0; }
extern "C" void** __fastcall GetDefinition(void* manager, void*, void** result, long index) { int k = index - 0x1234; CHECK(manager == g_manager && (k == 0 || k == 1)); *result = g_def[k]; ++At<long>(g_def[k], 4); return result; }
static void __fastcall DeleteDefinition(void* d) { Log(d == g_def[0] ? "def-gone" : d == g_def[1] ? "def2-gone" : "base-gone"); }
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void SetLookup(bool has, long count)            // count: what others hold of the wanted definition; 0 = the row's own handle is the last
{
    int i; for (i = 0; i < 32; ++i) g_baseTable[i] = (void*)Wrong; for (i = 0; i < 8; ++i) g_defTable[i] = (void*)Wrong;
    g_baseTable[1] = g_defTable[1] = (void*)DeleteDefinition; g_baseTable[14] = (void*)GetInfo; memset(g_base, 0, sizeof g_base); memset(g_def, 0, sizeof g_def); g_looked = 0;
    for (i = 0; i < 2; ++i) { At<void*>(g_base[i], 0) = g_baseTable; At<long>(g_base[i], 4) = 3; At<void*>(g_base[i], 0x1C) = g_manager; At<void*>(g_def[i], 0) = g_defTable; At<long>(g_def[i], 4) = count; g_has[i] = has; }
}
#define LOOKED(times, count) CHECK(g_looked == (times) && g_strings == 0 && At<long>(g_def[0], 4) == (count) && At<long>(g_base[0], 4) == 3 && At<long>(g_base[1], 4) == 3)
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetDefinition@16")

extern "C" void __fastcall Function(void* self, void* edx, long type, bool a, bool b);
#pragma comment(linker, "/alternatename:@Function@20=?OnItemAdded@CTCInventoryWeapons@@MAEXJ_N0@Z")
static char g_self[0x160]; static bool g_melee, g_shoots, g_alive[2], g_a, g_b; static long g_class;
static long g_number; static bool g_known = true;
extern "C" void* __fastcall GetManager(const void* self) { CHECK(self == g_self); return g_manager; }
extern "C" void** __fastcall GetConstDefinition(void* manager, void*, void** result, long index) { CHECK(manager == g_manager && index == g_number); *result = g_known ? g_base[0] : 0; if (g_known) ++At<long>(g_base[0], 4); return result; }
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@GetManager@4")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetConstDefinition@16")
extern "C" void __fastcall BaseAdded(void* self, void*, long type, bool a, bool b) { CHECK(self == g_self && type == g_number && a == g_a && b == g_b); Log("base"); }
extern "C" bool __fastcall IsMelee(long c) { CHECK(c == g_class); Log("melee?"); return g_melee; }
extern "C" bool __fastcall Shoots(long c) { CHECK(c == g_class); Log("shoots?"); return g_shoots; }
extern "C" void __fastcall SetActive(void* self, void*, long type, void* component) { CHECK(self == g_self && type == g_number && component == 0); Log("take"); }
extern "C" void __fastcall Refresh(void* self) { CHECK(self == g_self); Log("refresh"); }
class CThing; template<class T> class CIntelligentPointer; template<class T> bool __fastcall IS_THING_ALIVE(const T&);
template<> bool __fastcall IS_THING_ALIVE(const CIntelligentPointer<CThing>& pointer) { int i = (char*)&pointer == g_self + 0x141; CHECK((char*)&pointer == g_self + (i ? 0x141 : 0x134)); Log(i ? "second?" : "first?"); return g_alive[i]; }
#pragma comment(linker, "/alternatename:?OnItemAdded@CTCInventoryBase@NInventory@@MAEXJ_N0@Z=@BaseAdded@20")
#pragma comment(linker, "/alternatename:?IsMeleeWeaponClass@CTCWeapon@@SI_NW4EWeaponClass@@@Z=@IsMelee@4")
#pragma comment(linker, "/alternatename:?IsProjectileWeaponClass@CTCWeapon@@SI_NW4EWeaponClass@@@Z=@Shoots@4")
#pragma comment(linker, "/alternatename:?SetThingAsActiveWeapon@CTCInventoryWeapons@@QAEXJPAVCComponent@NUISystem@@@Z=@SetActive@16")
#pragma comment(linker, "/alternatename:?RefreshSheathedWeapons@CTCInventoryWeapons@@QAEXXZ=@Refresh@4")
int main()
{
    for (int k = 0; k < 512; ++k) {
        #define F(n) (((k >> (n)) & 1) != 0)
        bool has = F(0), lastBase = F(2); int count = k >> 1 & 1; g_melee = F(3); g_shoots = F(4); g_alive[0] = F(5); g_alive[1] = F(6); g_a = F(7); g_b = F(8); g_class = 3 + k; g_number = 0x10000 + k; SetLookup(has, count); if (lastBase) At<long>(g_base[0], 4) = 0; At<long>(g_def[0], 0x2C) = g_class;
        char want[160]; strcpy(want, "base "); if (has) { bool taken = g_melee && !g_alive[0]; strcat(want, "melee? "); if (g_melee) strcat(want, "first? "); if (taken) strcat(want, "take "); else { strcat(want, "shoots? "); if (g_shoots) strcat(want, "second? "); if (g_shoots && !g_alive[1]) strcat(want, "take "); } strcat(want, "refresh "); if (!count) strcat(want, "def-gone "); } if (lastBase) strcat(want, "base-gone ");
        Function(g_self, 0, g_number, g_a, g_b); EXPECT(want); if (lastBase) At<long>(g_base[0], 4) += 3; LOOKED(1, count);
    }
    printf(g_fails ? "005cbc36_TEST FAIL\n" : "005cbc36_TEST PASS\n");
    return g_fails ? 1 : 0;
}
