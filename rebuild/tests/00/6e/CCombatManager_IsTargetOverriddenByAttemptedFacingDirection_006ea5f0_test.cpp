// Behaviour test for 0x006EA5F0: CCombatManager::IsTargetOverriddenByAttemptedFacingDirection(creature, target, facing) -- true when the target lies outside the arc round the attempted facing
// The arc is 60 degrees or that of the weapon definition, of the thing carried if it lives, else of the creature; 11 directions each in three planes, a hair to each side of the 60 degrees, a target at the same place, other holders of the definitions or none.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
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

extern "C" bool __fastcall Function(void* self, void* edx, void* creature, void* target, const float* facing);
#pragma comment(linker, "/alternatename:@Function@20=?IsTargetOverriddenByAttemptedFacingDirection@CCombatManager@@QBE_NABVCThingCreatureBase@@ABVCThing@@ABVC3DVector@@@Z")
extern "C" { float g_zero = 1e-4f; } static char g_self[4], g_creature[0xC0], g_target[0xC0], g_carried[0xC0], g_component[4], g_other[4]; static float g_pos[2][3]; static void* g_inHand;
extern "C" const float* __fastcall GetPos(const void* thing) { CHECK(thing == g_creature || thing == g_target); return g_pos[thing == g_target]; }
extern "C" void* __fastcall GetInHand(const void* component) { CHECK(component == g_component); return g_inHand; }
extern "C" float* __fastcall Normalise(float* v) { double l = sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); for (int i = 0; i < 3; ++i) v[i] = (float)(v[i] / l); return v; }
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_g_zero")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@GetPos@4")
#pragma comment(linker, "/alternatename:?GetThingInPrimarySlot@CTCCarrying@@QBEPAVCThing@@XZ=@GetInHand@4")
#pragma comment(linker, "/alternatename:?AccurateNormalise@C3DVector@@QAEAAV1@XZ=@Normalise@4")
int main()
{
    static const float arcs[2] = { 20.0f, 100.0f }; static const float planes[3][2][3] = { { { 1, 0, 0 }, { 0, 1, 0 } }, { { 0, 0, 1 }, { 0.6f, 0.8f, 0 } }, { { 0.48f, 0.64f, 0.6f }, { -0.8f, 0.6f, 0 } } };
    for (int k = 0; k < 64; ++k) for (int p = 0; p < 3; ++p) for (int d = 0; d < 12; ++d) {
        bool has0 = (k & 1) != 0, has1 = (k & 2) != 0, carries = (k & 4) != 0, inHand = (k & 8) != 0, dead = (k & 16) != 0; int count = k >> 5; SetLookup(has0, count); g_has[1] = has1; At<float>(g_def[0], 0xCC) = arcs[0]; At<float>(g_def[1], 0xCC) = arcs[1];
        Part parts[3] = { { 0x44, g_other } }; int n = 1; if (carries) { parts[n].Type = 0x46; parts[n++].Object = g_component; } parts[n].Type = 0x90; parts[n++].Object = 0;
        memset(g_creature, 0, sizeof g_creature); memset(g_carried, 0, sizeof g_carried); SetParts(g_creature, parts, n); g_inHand = inHand ? g_carried : 0; At<void*>(g_creature, 0x70) = g_base[0]; At<void*>(g_carried, 0x70) = g_base[1]; At<unsigned char>(g_carried, 0x91) = dead ? 0xFF : 0xFE;
        double angle = d * 17 * 3.14159265358979 / 180; g_pos[0][0] = 100.0f; g_pos[0][1] = 50.0f; g_pos[0][2] = 7.0f; memcpy(g_pos[1], g_pos[0], sizeof g_pos[0]); if (d < 11) for (int i = 0; i < 3; ++i) g_pos[1][i] += (float)(8 * (cos(angle) * planes[p][0][i] + sin(angle) * planes[p][1][i]));
        int which = carries && inHand && !dead; bool has = which ? has1 : has0; float arc = has ? arcs[which] : 60.0f;
        CHECK(Function(g_self, 0, g_creature, g_target, planes[p][0]) == (d < 11 && d * 17 > arc)); EXPECT(d < 11 && has && !count ? which ? "def2-gone " : "def-gone " : ""); LOOKED(d < 11, count); CHECK(At<long>(g_def[1], 4) == count);
    }
    memset(g_creature, 0, sizeof g_creature); At<void*>(g_creature, 0x70) = g_base[0];
    for (int side = 0; side < 2; ++side) { SetLookup(false, 1); memset(g_pos, 0, sizeof g_pos); g_pos[1][0] = side ? 0.5000001f : 0.4999999f; g_pos[1][1] = 0.8660254f; CHECK(Function(g_self, 0, g_creature, g_target, planes[0][0]) == !side); }            // cos 60 = 0.5
    SetLookup(true, 1); At<long>(g_base[0], 4) = 0; CHECK(Function(g_self, 0, g_creature, g_target, planes[0][1]) == true); EXPECT("base-gone "); CHECK(At<long>(g_base[0], 4) == 0);            // nobody else holds the creature's definition
    printf(g_fails ? "006ea5f0_TEST FAIL\n" : "006ea5f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
