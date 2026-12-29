// Behaviour test for 0x008CC8E0: CCreatureAction_BalverineLungeAttack::Initialise()
// The animation, the hero can no longer push the balverine, a new hit-on-collision component with the damage of the definition unless there is one already, the frame of the lunge, then the base. Other holders of the definition or none.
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
static void* __fastcall GetInfo(void* base, void*, Text** name) { int k = base == g_base[1]; CHECK(base == g_base[k] && !strcmp((*name)->Chars, "CBalverineBattleDef")); ++g_looked; return g_has[k] ? g_info[k] : 0; }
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

static char g_self[0x120], g_thing[0x80], g_hit[0x20]; static void* g_physics[1]; static void* g_physicsTable[90];
extern "C" void __fastcall SetAnimation(void* p, void* edx, Text** name) { CHECK(p == g_self && !strcmp((*name)->Chars, "STRIKE_MEDIUM_LUNGE")); Log("animation"); }
extern "C" void* __fastcall GetItem(const void* p) { CHECK(p == g_self + 8); return g_thing; }
static void __fastcall SetPushable(void* p, void* edx, long value) { CHECK(p == g_physics && (value & 0xff) == 0); Log("push"); }
extern "C" void* __fastcall AddTC(void* p, void* edx, Text** name, long active, const void* params) { CHECK(p == g_thing && !strcmp((*name)->Chars, "CTCHitOnCollision") && (active & 0xff) == 0 && params == 0); Log("add"); return g_hit; }
extern "C" void __fastcall SetLunged() { Log("lunged"); }
extern "C" void __fastcall InitBase(void* p) { CHECK(p == g_self); Log("base"); }
#pragma comment(linker, "/alternatename:?SetCombatAnimation@CCombatActionBase@@QAEXABVCCharString@@@Z=@SetAnimation@12")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
#pragma comment(linker, "/alternatename:?AddTC@CThing@@QAEPAVCTCBase@@ABVCCharString@@_NPBVCTCParamsBase@@@Z=@AddTC@20")
#pragma comment(linker, "/alternatename:?SetLungedThisFrame@NBalverineCombat@@YIXXZ=@SetLunged@0")
#pragma comment(linker, "/alternatename:?Initialise@CCombatActionBase@@UAEXXZ=@InitBase@4")
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?Initialise@CCreatureAction_BalverineLungeAttack@@UAEXXZ")
int main()
{
    int i; for (i = 0; i < 90; ++i) g_physicsTable[i] = (void*)Wrong; g_physicsTable[84] = (void*)SetPushable; g_physics[0] = g_physicsTable;
    for (int k = 0; k < 8; ++k) {
        bool has = (k & 1) != 0, there = (k & 4) != 0; int count = k >> 1 & 1; SetLookup(has, count); At<void*>(g_thing, 0x60) = g_physics; At<void*>(g_thing, 0x70) = g_base[0]; At<long>(g_thing, 0x38) = there ? 0x100 : ~0x100; At<float>(g_def[0], 0x40) = 12.5f; memset(g_hit, 0x55, sizeof g_hit); g_hit[0x19] = 0; g_hit[0x1A] = 1;
        Function(g_self); char want[80]; sprintf(want, "animation push %s%slunged base ", there ? "" : "add ", !there && has && !count ? "def-gone " : ""); EXPECT(want); LOOKED(!there, count);
        CHECK(g_hit[0x19] == (there ? 0 : 1) && g_hit[0x1A] == (there ? 1 : 0) && g_hit[0x18] == 0x55 && g_hit[0x1B] == 0x55); CHECK(!there && has ? At<float>(g_hit, 0x1C) == 12.5f : At<long>(g_hit, 0x1C) == 0x55555555);
    }
    printf(g_fails ? "008cc8e0_TEST FAIL\n" : "008cc8e0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
