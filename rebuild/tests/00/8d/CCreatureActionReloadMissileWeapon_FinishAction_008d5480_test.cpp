// Behaviour test for 0x008D5480: CCreatureAction_ReloadMissileWeapon::FinishAction() -- living ammunition in the hands of a creature that carries is taken away and killed, and the weapon in its hand is loaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct Part { long Type; void* Object; };
static void SetParts(char* thing, Part* parts, int n)
{
    static Part copies[64][24]; static int calls; static unsigned long turn; int i, k = 0, left; turn = turn * 1103515245u + 12345u; left = !n || (turn >> 24) % 2 ? -1 : (int)((turn >> 16 & 0xFF) % n); ++calls; memset(thing + 0x20, 0, 36);
    if (left >= 0) {                                    // one component has its bit, but no entry in the map: Fable.exe reads the entry behind the last one then
        Part* copy = copies[calls % 64]; for (i = 0; i < n; ++i) if (i != left) copy[k++] = parts[i]; copy[k].Type = 0x7FFFFFFF; copy[k].Object = parts[left].Object; copy[k + 1].Type = copy[k + 2].Type = 0x7FFFFFFF; copy[k + 1].Object = copy[k + 2].Object = thing; for (i = 0; i < n; ++i) At<unsigned long>(thing, 0x20 + (parts[i].Type >> 5) * 4) |= 1UL << (parts[i].Type & 31); parts = copy; n = k;
    }
    for (i = 0; i < n; ++i) At<unsigned long>(thing, 0x20 + (parts[i].Type >> 5) * 4) |= 1UL << (parts[i].Type & 31); At<Part*>(thing, 0x44) = parts; At<Part*>(thing, 0x48) = parts + n; At<Part*>(thing, 0x4C) = parts + n + 2;
}

// The intelligent pointer: { table, object }. The number of living pointers is counted.
struct Pointer { void* Table; void* Item; }; static int g_pointers;
extern "C" void* __fastcall MakePointer(Pointer* self) { self->Table = 0; self->Item = 0; ++g_pointers; return self; }
extern "C" void __fastcall FreePointer(Pointer* self) { CHECK(self->Table != 0); self->Item = (void*)1; --g_pointers; }
extern "C" void __fastcall SetItem(Pointer* self, void*, void* item) { self->Item = item; }
extern "C" void* __fastcall GetItem(Pointer* self) { return self->Item; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@MakePointer@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@FreePointer@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
static int Add(Part* parts, int n, long type, void* object) { parts[n].Type = type; parts[n].Object = object; return n + 1; }
static char g_carrying[4], g_ammo[0x100], g_creature[0x100], g_weaponThing[0x100], g_weapon[4], g_action[0x100], g_other[4]; static void* g_inHand;
extern "C" void __fastcall RemoveThing(void* self, void*, void* thing) { CHECK(self == g_carrying && thing == g_ammo); Log("remove"); }
extern "C" void __fastcall Kill(void* self, void*, long now) { CHECK(self == g_ammo && now == 1); Log("kill"); }
extern "C" void* __fastcall GetPrimary(void* self) { CHECK(self == g_carrying && At<void*>(g_action, 0xAC) == 0 && g_pointers == 0); Log("primary"); return g_inHand; }
extern "C" void __fastcall SetLoaded(void* self, void*, long loaded, void* thing) { CHECK(self == g_weapon && loaded == 1 && thing == 0); Log("loaded"); }
extern "C" void __fastcall BaseFinish(void* self) { CHECK(self == g_action); Log("base"); }
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?FinishAction@CCreatureAction_ReloadMissileWeapon@@UAEXXZ")
#pragma comment(linker, "/alternatename:?RemoveThing@CTCCarrying@@QAEXAAVCThing@@@Z=@RemoveThing@12")
#pragma comment(linker, "/alternatename:?Kill@CThing@@QAEX_N@Z=@Kill@12")
#pragma comment(linker, "/alternatename:?GetThingInPrimarySlot@CTCCarrying@@QBEPAVCThing@@XZ=@GetPrimary@4")
#pragma comment(linker, "/alternatename:?SetProjectileWeaponLoaded@CTCWeapon@@QAEX_NPAVCThing@@@Z=@SetLoaded@16")
#pragma comment(linker, "/alternatename:?FinishAction@CCreatureActionBase@@UAEXXZ=@BaseFinish@4")

int main()
{
    for (int round = 0; round < 32; ++round) for (int k = 0; k < 3 * 2 * 4 * 4; ++k) {
        int ammo = k % 3, near = k / 24, hand = k / 6 % 4; bool carries = (k / 3 & 1) != 0;   // ammo: none, dead, living; hand: empty, dead weapon, no weapon, weapon
        memset(g_ammo, 0xFE, sizeof g_ammo); memset(g_creature, 0, sizeof g_creature); memset(g_weaponThing, 0, sizeof g_weaponThing); memset(g_action, 0x5A, sizeof g_action);
        if (ammo == 1) g_ammo[0x91] = 1; g_weaponThing[0x91] = hand == 1 ? 3 : 6; g_inHand = hand ? g_weaponThing : 0;
        At<void*>(g_action, 0xC) = g_creature; At<void*>(g_action, 0xA8) = &g_action; At<void*>(g_action, 0xAC) = ammo ? g_ammo : 0;
        Part a[4], b[4]; int n = 0; if (near & 1) n = Add(a, n, 0x42, g_other); if (carries) n = Add(a, n, 0x46, g_carrying); if (near & 2) n = Add(a, n, 0x47, g_other); SetParts(g_creature, a, n);
        n = 0; if (near & 1) n = Add(b, n, 0x46, g_other); if (hand != 2) n = Add(b, n, 0x48, g_weapon); if (near & 2) n = Add(b, n, 0x4A, g_other); SetParts(g_weaponThing, b, n);
        Function(g_action); EXPECT(ammo != 2 || !carries ? "base " : hand == 3 ? "remove kill primary loaded base " : "remove kill primary base ");
        CHECK(g_pointers == 0 && At<void*>(g_action, 0xA8) == &g_action && At<void*>(g_action, 0xAC) == (ammo == 2 && !carries || ammo == 1 ? g_ammo : 0));
    }
    printf(g_fails ? "008d5480_TEST FAIL\n" : "008d5480_TEST PASS\n");
    return g_fails ? 1 : 0;
}
