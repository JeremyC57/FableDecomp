// Behaviour test for 0x008C89D0: CCreatureAction_BanditKingThrowWeapons::PerformAction() -- the bandit king throws what he has in his right and left hand at the target; the next weapon of the right one is kept
// A king who is absent, dead or alive, with and without a boss component; each hand empty, with a dead or a living thing, with and without a definition; a shot that is not made, one with and one without a shot component.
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

struct Part { long Type; void* Object; };
static void SetParts(char* thing, Part* parts, int n) { memset(thing + 0x20, 0, 36); for (int i = 0; i < n; ++i) At<unsigned long>(thing, 0x20 + (parts[i].Type >> 5) * 4) |= 1UL << (parts[i].Type & 31); At<Part*>(thing, 0x44) = parts; At<Part*>(thing, 0x48) = parts + n; At<Part*>(thing, 0x4C) = parts + n; }

static char g_self[0x120], g_creature[0xC0], g_target[0xC0];
extern "C" void* __fastcall GetItem(void** pointer) { CHECK((char*)pointer == g_self + 8 || (char*)pointer == g_self + 0xA8); return pointer[1]; }
extern "C" long __fastcall GetAccuracy(const void* creature) { CHECK(creature == g_creature); return 37; }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
#pragma comment(linker, "/alternatename:?GetShotAccuracyPercentage@CThingCreatureBase@@QBEJXZ=@GetAccuracy@4")

extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?PerformAction@CCreatureAction_BanditKingThrowWeapons@@UAEXXZ")
static char g_weapon[2][0xC0], g_shot[0xC0], g_carrying[4], g_boss[0x20], g_shotComponent[4]; static void* g_hand[2]; static bool g_made; static void* g_physicsTable[48]; static void* g_physics[1] = { g_physicsTable };
extern "C" void* __fastcall PeekManager(const void* self) { CHECK(self == g_self); return g_manager; }
extern "C" long __fastcall GetIndex(void* manager, void*, Text** name) { int left = !strcmp((*name)->Chars, "CARRY_SLOT_LEFT_HAND"); CHECK(manager == g_manager && (left || !strcmp((*name)->Chars, "CARRY_SLOT_RIGHT_HAND"))); return 70 + left; }
extern "C" void* __fastcall Take(void* carrying, void*, long slot, bool immediately) { CHECK(carrying == g_carrying && (slot == 70 || slot == 71) && !immediately); Log(slot == 70 ? "right" : "left"); return g_hand[slot - 70]; }
extern "C" void* __fastcall Shoot(char* weapon, void* shooter, void* origin, void* target, float accuracy, float a, float b, void** ability, long last) { CHECK((weapon == g_weapon[0] || weapon == g_weapon[1]) && shooter == g_creature && origin == weapon && target == g_target && accuracy == 37.0f && a == 1.0f && b == 1.0f && *ability == 0 && last == -1); Log("shoot"); return g_made ? g_shot : 0; }
static void __fastcall SetFlags(void* physics, void*, long flags) { CHECK(physics == g_physics && flags == 2); Log("flags"); }
extern "C" void __fastcall KnockDown(void* component, void*, bool on) { CHECK(component == g_shotComponent && on); Log("knock"); }
#pragma comment(linker, "/alternatename:?PeekDefinitionManager@CCreatureActionBase@@IBEABVCGameDefinitionManager@@XZ=@PeekManager@4")
#pragma comment(linker, "/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=@GetIndex@12")
#pragma comment(linker, "/alternatename:?RemoveThingInCarrySlot@CTCCarrying@@QAEPAVCThing@@J_N@Z=@Take@16")
#pragma comment(linker, "/alternatename:?CreateShot@NThingShot@@YIPAVCThing@@AAV2@PAV2@1PBV2@MMMABV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@J@Z=@Shoot@36")
#pragma comment(linker, "/alternatename:?SetKnockDown@CTCShotDefinitionBase@NThingShot@@QAEX_N@Z=@KnockDown@12")
int main()
{
    int i; for (i = 0; i < 48; ++i) g_physicsTable[i] = (void*)Wrong; g_physicsTable[43] = (void*)SetFlags; Part parts[2] = { { 0x46, g_carrying }, { 0xAD, g_boss } }; Part shotParts[2] = { { 0x46, 0 }, { 0x77, g_shotComponent } };
    for (int k = 0; k < 2304; ++k) {
        int king = k % 4, hand[2]; hand[0] = k / 4 % 3; hand[1] = k / 12 % 3; bool boss = k / 36 % 2 != 0, hasDef = k / 72 % 2 != 0, has = k / 144 % 2 != 0, component = k / 288 % 2 != 0; g_made = k / 576 % 2 != 0; int count = k / 1152; SetLookup(has, count); At<long>(g_def[0], 0xC8) = 0x5678;
        memset(g_self, 0, sizeof g_self); memset(g_creature, 0, sizeof g_creature); memset(g_weapon, 0, sizeof g_weapon); At<void*>(g_self, 0xC) = king ? g_creature : 0; At<void*>(g_self, 0xAC) = g_target; SetParts(g_creature, parts, 1 + boss); At<unsigned char>(g_creature, 0x91) = king == 1 ? 0xFF : 0xFE; At<long>(g_boss, 0x1C) = -9;
        for (i = 0; i < 2; ++i) { g_hand[i] = hand[i] ? g_weapon[i] : 0; At<unsigned char>(g_weapon[i], 0x91) = hand[i] == 1; At<void*>(g_weapon[i], 0x70) = hasDef ? g_base[0] : 0; } SetParts(g_shot, shotParts, 1 + component); At<void*>(g_shot, 0x60) = g_physics;
        bool alive = king > 1, asks = alive && hand[0] == 2 && hasDef; char want[200] = ""; if (alive) for (i = 0; i < 2; ++i) { strcat(want, i ? "left " : "right "); if (hand[i] == 2) { if (i == 0 && asks && has && !count) strcat(want, "def-gone "); strcat(want, "shoot "); if (g_made) strcat(want, component ? "flags knock " : "flags "); } }
        Function(g_self); EXPECT(want); LOOKED(asks, count); CHECK(At<long>(g_boss, 0x1C) == (asks && has && boss ? 0x5678 : -9));
    }
    printf(g_fails ? "008c89d0_TEST FAIL\n" : "008c89d0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
