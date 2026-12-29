// Behaviour test for 0x008F3100: CCreatureAction_DragonLandFireball::PerformAction() -- makes the object of the shot of the weapon definition at DRAGON_MOUTH_DUMMY and starts it at the target
// The object is made or not; other holders of the two definitions or none; every argument of the callees.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z=_Unused")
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

extern "C" void** __fastcall GetConstDefinition(void* manager, void*, void** result, long index) { CHECK(manager == g_manager && index == 0x777); *result = g_def[1]; ++At<long>(g_def[1], 4); return result; }
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z=@GetConstDefinition@16")
static int g_pointers;
extern "C" void* __fastcall MakePointer(void** self) { self[0] = 0; self[1] = 0; ++g_pointers; return self; }
extern "C" void __fastcall FreePointer(void** self) { --g_pointers; }
extern "C" void __fastcall SetItem(void** self, void*, void* item) { self[1] = item; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@MakePointer@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@FreePointer@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")

extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?PerformAction@CCreatureAction_DragonLandFireball@@UAEXXZ")
static char g_self[0x120], g_creature[0xC0], g_target[0xC0], g_object[0xC0], g_world[0x20], g_appearance[4], g_component[4]; static bool g_made; extern "C" { char g_table[4]; }
extern "C" void* __fastcall GetItem(void** pointer) { return pointer[1]; }
extern "C" void* __fastcall GetWorld(void* self) { CHECK(self == g_self); return g_world; }
extern "C" const float* __fastcall GetPos(const void* thing) { static const float pos[3] = { 1.5f, 2.5f, 3.5f }; CHECK(thing == g_creature); return pos; }
extern "C" bool __fastcall GetDummy(void* appearance, void*, Text** name, long a, unsigned long b, float* pos, float* orientation, float scale) { CHECK(appearance == g_appearance && !strcmp((*name)->Chars, "DRAGON_MOUTH_DUMMY") && a == 0 && b == 0 && scale == 1.0f && pos[0] == 1.5f && pos[1] == 2.5f && pos[2] == 3.5f); pos[2] = 9.0f; Log("dummy"); return true; }
extern "C" void* __fastcall Create(long def, const float* pos, long player, void* orientation, unsigned long flags, Text** name) { CHECK(def == 0x4321 && pos[0] == 1.5f && pos[1] == 2.5f && pos[2] == 9.0f && player == -3 && orientation == 0 && flags == 0 && !(*name)->Chars[0]); Log("create"); return g_made ? g_object : 0; }
extern "C" long __fastcall GetAccuracy(const void* creature) { CHECK(creature == g_creature); return 37; }
extern "C" void* __fastcall GetText(void* table, void*, Text** result, long index) { CHECK(table == g_table && index == 55); Text* t = new Text; t->Chars = "CTCShotX"; t->Length = 8; *result = t; ++g_strings; return result; }
extern "C" void* __fastcall AddTC(void* thing, void*, Text** name, bool active, void* params) { CHECK(thing == g_object && !strcmp((*name)->Chars, "CTCShotX") && active && params == 0); Log("add"); return g_component; }
extern "C" void __fastcall Init(void* self, void*, char* def, void* shooter, void* weapon, void* target, float accuracy, float damage, float time, void** ability) { CHECK(self == g_component && def == g_def[1] && shooter == g_creature && weapon == 0 && target == g_target && accuracy == 37.0f && damage == 1.0f && time == 0.0f && *ability == 0); --At<long>(def, 4); Log("init"); }            // a handle passed by value: the callee gives it back
#pragma comment(linker, "/alternatename:?GDefStringTable@@3VCDefStringTable@@A=_g_table")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
#pragma comment(linker, "/alternatename:?GetWorld@CCreatureActionBase@@IAEAAVCWorld@@XZ=@GetWorld@4")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@GetPos@4")
#pragma comment(linker, "/alternatename:?GetDummyObject@CTCGraphicAppearance@NGraphicAppearance@@QBE_NABVCCharString@@JKAAVC3DVector@@AAVCRightHandedSet@@M@Z=@GetDummy@32")
#pragma comment(linker, "/alternatename:?Create@CThingObject@@SIPAV1@JABVC3DVector@@JPBVCRightHandedSet@@KABVCCharString@@@Z=@Create@24")
#pragma comment(linker, "/alternatename:?GetShotAccuracyPercentage@CThingCreatureBase@@QBEJXZ=@GetAccuracy@4")
#pragma comment(linker, "/alternatename:?GetString@CDefStringTable@@QBE?AVCCharString@@J@Z=@GetText@16")
#pragma comment(linker, "/alternatename:?AddTC@CThing@@QAEPAVCTCBase@@ABVCCharString@@_NPBVCTCParamsBase@@@Z=@AddTC@20")
#pragma comment(linker, "/alternatename:?Init@CTCShotDefinitionBase@NThingShot@@QAEXV?$CDefPointer@$$CBVCThingShotDef@@@@PAVCThing@@1PBV4@MMMABV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@@Z=@Init@40")
int main()
{
    for (int k = 0; k < 8; ++k) {
        g_made = (k & 1) != 0; int count = k >> 1 & 1, count2 = k >> 2; SetLookup(true, count); At<long>(g_def[1], 4) = count2; At<long>(g_def[0], 0xA0) = 0x777; At<long>(g_def[1], 0x7C) = 0x4321; At<long>(g_def[1], 0x60) = 55; g_pointers = 0;
        memset(g_self, 0, sizeof g_self); At<void*>(g_self, 0xC) = g_creature; At<void*>(g_self, 0xAC) = g_target; At<void*>(g_world, 0x10) = g_manager; At<void*>(g_creature, 0x70) = g_base[0]; At<void*>(g_creature, 0x64) = g_appearance; At<char>(g_creature, 0x90) = -3;
        char want[100]; sprintf(want, "dummy create %s%s%s", g_made ? "add init " : "", count2 ? "" : "def2-gone ", count ? "" : "def-gone "); Function(g_self); EXPECT(want); LOOKED(1, count); CHECK(At<long>(g_def[1], 4) == count2 && g_pointers == 0 && At<void*>(g_self, 0x118) == (g_made ? g_object : 0));
    }
    printf(g_fails ? "008f3100_TEST FAIL\n" : "008f3100_TEST PASS\n");
    return g_fails ? 1 : 0;
}
