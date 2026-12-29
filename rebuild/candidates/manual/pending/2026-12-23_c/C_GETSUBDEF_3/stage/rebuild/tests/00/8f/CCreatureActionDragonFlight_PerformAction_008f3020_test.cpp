// Behaviour test for 0x008F3020: CCreatureAction_DragonFlight::PerformAction() -- fires the shot of the weapon definition at the target
// With and without a target and a weapon definition, other holders of the definition or none.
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

static char g_self[0x120], g_creature[0xC0], g_target[0xC0];
extern "C" void* __fastcall GetItem(void** pointer) { CHECK((char*)pointer == g_self + 8 || (char*)pointer == g_self + 0xA8); return pointer[1]; }
extern "C" long __fastcall GetAccuracy(const void* creature) { CHECK(creature == g_creature); return 37; }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
#pragma comment(linker, "/alternatename:?GetShotAccuracyPercentage@CThingCreatureBase@@QBEJXZ=@GetAccuracy@4")

extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?PerformAction@CCreatureAction_DragonFlight@@UAEXXZ")
extern "C" void* __fastcall Shoot(long shot, void* shooter, void* origin, void* target, float accuracy, float a, float b, void** ability, void* offset, void* hands) { CHECK(shot == 0x777 && shooter == g_creature && origin == 0 && target == g_target && accuracy == 37.0f && a == 1.0f && b == 1.0f && *ability == 0 && offset == 0 && hands == 0); Log("shoot"); return 0; }
#pragma comment(linker, "/alternatename:?CreateShot@NThingShot@@YIPAVCThing@@JPAV2@0PBV2@MMMABV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@PBVC3DVector@@PBVCRightHandedSet@@@Z=@Shoot@40")
int main()
{
    for (int k = 0; k < 8; ++k) {
        bool target = (k & 1) != 0, has = (k & 2) != 0; int count = k >> 2; SetLookup(has, count); At<long>(g_def[0], 0xA0) = 0x777; At<void*>(g_self, 0xC) = g_creature; At<void*>(g_self, 0xAC) = target ? g_target : 0; At<void*>(g_creature, 0x70) = g_base[0];
        Function(g_self); EXPECT(!target || !has ? "" : count ? "shoot " : "shoot def-gone "); LOOKED(target, count);
    }
    printf(g_fails ? "008f3020_TEST FAIL\n" : "008f3020_TEST PASS\n");
    return g_fails ? 1 : 0;
}
