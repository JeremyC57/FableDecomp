// Behaviour test for 0x007ED2C0: CTCCarriedActionUseGiveBeer::OnActionUse(thing) -- an idle creature gives the beer to the drinker it targets, who then counts ten seconds of drinking, or drinks it itself
// Busy or idle; without targeting; a target of another kind, out of range, that does not drink, that drinks; the components in their maps between neighbours and behind the end.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void LogF(const char* format, ...) { char line[200]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); Log(line); }

extern "C" void __fastcall Function(void* self, void* edx, void* thing);
#pragma comment(linker, "/alternatename:@Function@12=?OnActionUse@CTCCarriedActionUseGiveBeer@@UAEXAAVCThing@@@Z")
extern "C" { float g_unit; }
#pragma comment(linker, "/alternatename:?DrunkennessDeltaPerSecondOfDrinking@CTCDrunkenness@@0MB=_g_unit")
static char g_self[0x20], g_user[0x60], g_target[0x60], g_beer[4], g_drinker[0x20]; static long g_maps[2][8]; static void* g_slots[60]; static void* g_targeting; static void* g_action; static bool g_busy, g_kind, g_range;
static long __fastcall Wrong(void*) { CHECK(!"slot"); exit(1); return 0; }
static void* __fastcall GetTarget(const void* targeting) { CHECK(targeting == &g_targeting); return g_target; }
static bool __fastcall InRange(const void* targeting, void*, long type) { CHECK(targeting == &g_targeting && type == 2); return g_range; }
extern "C" bool __fastcall IsBusy(const void* user) { CHECK(user == g_user); return g_busy; }
extern "C" void __fastcall BaseUse(void* self, void*, void* thing) { CHECK(self == g_self && thing == g_user); Log("base"); }
extern "C" bool __fastcall IsKind(const void* targeting, void*, long type) { CHECK(targeting == &g_targeting && type == 2); return g_kind; }
extern "C" void* __fastcall MakeGive(void* self, void*, void* giver, void* receiver, void* item) { CHECK(giver == g_user && receiver == g_target && item == g_beer); g_action = self; Log("give"); return self; }
extern "C" void* __fastcall MakeDrink(void* self, void*, void* drinker, void* drink) { CHECK(drinker == g_user && drink == g_beer); g_action = self; Log("drink"); return self; }
extern "C" bool __fastcall SetAction(void* user, void*, const void* action) { CHECK(user == g_user && action == g_action); Log("set"); return true; }
extern "C" void __fastcall EndPointer(void* pointer) { LogF("pointer%x", (char*)pointer - (char*)g_action); }
extern "C" void __fastcall EndBase(void* self) { CHECK(self == g_action); Log("end-base"); }
#pragma comment(linker, "/alternatename:?IsPerformingAnyAction@CThingCreatureBase@@QBE_NXZ=@IsBusy@4")
#pragma comment(linker, "/alternatename:?OnActionUse@CTCActionUseBase@@UAEXAAVCThing@@@Z=@BaseUse@12")
#pragma comment(linker, "/alternatename:?IsTargetedThingOfType@CTCTargetingBase@@QBE_NW4ETargetingType@@@Z=@IsKind@12")
#pragma comment(linker, "/alternatename:??0CCreatureAction_GiveItemToThing@@QAE@AAVCThingCreatureBase@@AAVCThing@@1@Z=@MakeGive@20")
#pragma comment(linker, "/alternatename:??0CCreatureAction_Drink@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z=@MakeDrink@16")
#pragma comment(linker, "/alternatename:?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z=@SetAction@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@EndPointer@4")
#pragma comment(linker, "/alternatename:??1CCreatureActionBase@@UAE@XZ=@EndBase@4")
static long g_decoy[0x18];
// the map of a thing: its part between neighbours one type below and one above; lost: the bit is set, but the part lies behind the end: the function takes the word behind the last entry
static void Set(char* thing, long* map, int type, bool has, void* part, bool lost) { memset(thing, 0, 0x60); long* e = map; *e++ = type - 1; *e++ = (long)g_decoy; if (has && !lost) { *e++ = type; *e++ = (long)part; } *e++ = type + 1; *e++ = (long)g_decoy; e[0] = 0; e[1] = lost ? (long)part : (long)g_decoy; if (has) At<unsigned long>(thing, 0x20 + (type >> 5) * 4) = 1UL << (type & 31); At<void*>(thing, 0x44) = map; At<void*>(thing, 0x48) = e; }
int main()
{
    for (int i = 0; i < 60; ++i) g_slots[i] = (void*)Wrong; g_slots[33] = (void*)GetTarget; g_slots[38] = (void*)InRange; g_targeting = g_slots; g_unit = 0.25f;
    for (int n = 0; n < 96; ++n) {
        int k = n % 32, lost = n / 32; g_busy = k & 1; bool aims = (k & 2) != 0, drinks = (k & 16) != 0; g_kind = (k & 4) != 0; g_range = (k & 8) != 0; At<void*>(g_self, 4) = g_beer; Set(g_user, g_maps[0], 8, aims, &g_targeting, lost == 1); Set(g_target, g_maps[1], 0xC3, drinks, g_drinker, lost == 2); memset(g_drinker, 0, sizeof g_drinker); At<float>(g_drinker, 0x10) = 1.0f;
        (FillStack(), Function)(g_self, 0, g_user); bool gives = aims && g_kind && g_range; EXPECT(g_busy ? "" : !gives ? "base drink set pointerb0 pointera8 end-base " : drinks ? "base give set pointerb0 pointera8 end-base " : "base "); CHECK(At<float>(g_drinker, 0x10) == (!g_busy && gives && drinks ? 3.5f : 1.0f));
    }
    printf(g_fails ? "007ed2c0_TEST FAIL\n" : "007ed2c0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
