// Behaviour test for 0x005C3A95 CTCInventoryWeapons::OnSerialise, linked with the row's object: after the base class it saves the definition of the active weapons (0 for one that is gone), whether they are carried in the
// hand (component 0x46), and the names of the confiscated and the last wielded weapons; on loading the names become definitions again. Every string that is made is destroyed.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }   // the other entries of the class tables

static int g_sink = 0, g_turn = 0;
static void Dirty() { char room[6000]; memset(room, ++g_turn % 3 ? 0xa5 : 0x5b, sizeof room); g_sink += room[g_sink & 7]; }      // the stack below holds a pattern, another one each time, so that a missing start value is seen
struct SComponent { long Type; void* Component; };
static char g_thing[0xc0];                                                                                  // type bits of the components +0x20, their map +0x44
static SComponent g_near[32][24]; static int g_nearAt; static char g_wrong[0x400];                           // the map gets neighbours of each entry that the thing has no bit for
static void Give(char* thing, long type, const SComponent* map, int count)
{
    thing[0x20 + type / 8] |= 1 << (type & 7); SComponent* out = g_near[g_nearAt++ & 31]; int n = 0;
    for (int i = 0; i < count; ++i) { if (!n || out[n - 1].Type < map[i].Type - 1) { out[n].Type = map[i].Type - 1; out[n++].Component = g_wrong; } if (n && out[n - 1].Type == map[i].Type) --n; out[n++] = map[i]; out[n].Type = map[i].Type + 1; out[n++].Component = g_wrong; }
    out[n].Type = 0x7fffffff; out[n].Component = g_wrong; Put(thing, 0x44, out); Put(thing, 0x48, out + n);
}
static char g_weapons[0x180], g_context[4], g_carry[4], g_melee[0x90], g_ranged[0x90], g_defs[4]; static void* g_items[2]; static bool g_saving, g_dead[2], g_holds[2], g_primary[2]; static int g_alive; static const char* g_names;
static const char* Name(const char* const* text) { return *text ? *text : "none"; }
extern "C" void __fastcall Refresh(const void* self) { Word(self == g_weapons ? "refresh; " : "refresh?; "); }
#pragma comment(linker, "/alternatename:?RefreshActiveWeaponData@CTCInventoryWeapons@@QBEXXZ=@Refresh@4")
extern "C" void __fastcall SerialiseBase(void* self, int, void* context, bool loading) { Word(self == g_weapons && context == g_context && loading == !g_saving ? "base; " : "base?; "); }
#pragma comment(linker, "/alternatename:?OnSerialise@CTCInventoryBase@NInventory@@MAEXAAVCPersistContext@@_N@Z=@SerialiseBase@16")
extern "C" bool __fastcall IsSaving(const void* context) { Word(context == g_context ? "" : "context?; "); return g_saving; }
#pragma comment(linker, "/alternatename:?IsSaving@CPersistContext@@QBE_NXZ=@IsSaving@4")
extern "C" void* __fastcall ItemOf(const void* pointer) { int at = (const char*)pointer - g_weapons; Word(at == 0x134 || at == 0x141 ? "" : "pointer?; "); return g_items[at == 0x141]; }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@ItemOf@4")
extern "C" bool __fastcall Holds(const void* carry, int, const void* thing) { Word(carry == g_carry ? "" : "carry?; "); return g_holds[thing == g_ranged]; }
#pragma comment(linker, "/alternatename:?IsCarryingThing@CTCCarrying@@QBE_NABVCThing@@@Z=@Holds@12")
extern "C" bool __fastcall InPrimary(const void* carry, int, const void* thing) { Word(carry == g_carry ? "" : "carry?; "); return g_primary[thing == g_ranged]; }
#pragma comment(linker, "/alternatename:?IsCarriedThingInPrimarySlot@CTCCarrying@@QBE_NABVCThing@@@Z=@InPrimary@12")
extern "C" void* __fastcall MakeText(const char** self) { *self = 0; ++g_alive; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@MakeText@4")
extern "C" void __fastcall DropText(const char** self) { *self = "gone"; --g_alive; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@4")
extern "C" void* __fastcall Assign(const char** self, int, const char* const* from) { *self = *from; return self; }
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@Assign@12")
extern "C" bool __fastcall Differs(const char* const* self, int, const char* text) { return strcmp(*self ? *self : "", text) != 0; }
#pragma comment(linker, "/alternatename:??9CCharString@@QBE_NPBD@Z=@Differs@12")
extern "C" void* __fastcall Definitions() { return g_defs; }
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@Definitions@0")
extern "C" long* __fastcall NameOf(const void* defs, int, long* result, long index) { Word(defs == g_defs ? "" : "defs?; "); *result = index; return result; }
#pragma comment(linker, "/alternatename:?GetDefNameFromGlobalIndex@CDefinitionManager@@QBE?AVCDefString@@J@Z=@NameOf@16")
extern "C" const char** __fastcall TextOf(const long* name, int, const char** result) { static const char* const names[5] = { "zero", "sword", "bow", "axe", "crossbow" }; *result = names[*name]; ++g_alive; return result; }
#pragma comment(linker, "/alternatename:??BCDefString@@QBE?AVCCharString@@XZ=@TextOf@12")
extern "C" long __fastcall IndexOf(const void* defs, int, const char* const* name) { Word(defs == g_defs ? "" : "defs?; "); return *name[0] * 100 + (*name)[1]; }
#pragma comment(linker, "/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=@IndexOf@12")
class CThing; class CCharString; class CDefIndex; template <class T> class CIntelligentPointer;
template <class T> bool __fastcall IS_THING_ALIVE(const T&);
template <> bool __fastcall IS_THING_ALIVE(const CIntelligentPointer<CThing>& pointer) { int at = (const char*)&pointer - g_weapons; Word(at == 0x134 || at == 0x141 ? "" : "pointer?; "); return !g_dead[at == 0x141]; }
class CPersistContext { public: template <class T> void Transfer(const char*, T&); template <class T> void Transfer(const char*, T&, const T&); };
static void Say(const void* context, const char* name) { Word(context == g_context ? "" : "context?; "); Word(name); Word(" "); }
template <> void CPersistContext::Transfer<bool>(const char* name, bool& value, const bool& other) { Say(this, name); Number(value); Word(other ? " or?; " : " or 0; "); }
template <> void CPersistContext::Transfer<bool>(const char* name, bool& value) { Say(this, name); Word("at "); Number((char*)&value - g_weapons); Word("; "); }
template <> void CPersistContext::Transfer<CDefIndex>(const char* name, CDefIndex& value) { Say(this, name); Word("at "); Number((char*)&value - g_weapons); Word("; "); }
template <> void CPersistContext::Transfer<CCharString>(const char* name, CCharString& value) { Say(this, name); if (g_saving) { Word(Name((const char**)&value)); } else if (g_names) { *(const char**)&value = *g_names ? g_names : 0; g_names += strlen(g_names) + 1; } Word("; "); }
extern "C" void __fastcall Serialise(void* self, int, void* context, unsigned long loading);   // a bool in the low byte
#pragma comment(linker, "/alternatename:@Serialise@16=?OnSerialise@CTCInventoryWeapons@@MAEXAAVCPersistContext@@_N@Z")

int main()
{
    static SComponent map[2] = { { 0x46, g_carry }, { 0x7fffffff, 0 } };
    memset(g_melee, 0x5b, sizeof g_melee); memset(g_ranged, 0x5b, sizeof g_ranged); Put(g_melee, 0x8c, (unsigned short)0x9001); Put(g_ranged, 0x8c, (unsigned short)77); g_items[0] = g_melee;
    #define TAIL "ActiveMeleeWeaponDefIndex2 at 316; ActiveRangedWeaponDefIndex2 at 332; "
    for (int c = 0; c < 256; ++c) {
        memset(g_weapons, 0x5b, sizeof g_weapons); memset(g_thing, 0, sizeof g_thing); Put(g_weapons, 4, (void*)g_thing); if (c & 1) Give(g_thing, 0x46, map, 1);
        g_saving = true; g_dead[0] = (c & 2) != 0; g_dead[1] = (c & 4) != 0; g_items[0] = c & 8 ? 0 : g_melee; g_items[1] = c & 16 ? 0 : g_ranged; if (!g_items[0]) g_dead[0] = true; if (!g_items[1]) g_dead[1] = true;
        g_holds[0] = (c & 32) != 0; g_holds[1] = (c & 64) != 0; g_primary[0] = (c & 128) != 0; g_primary[1] = (c & 2) != 0;
        Put(g_weapons, 0x160, c & 2 ? 0L : 1L); Put(g_weapons, 0x164, c & 4 ? 0L : 2L); Put(g_weapons, 0x168, c & 8 ? -5L : 3L); Put(g_weapons, 0x16c, c & 16 ? 0L : 4L);
        bool melee = c & 1 && g_items[0] && g_holds[0] && g_primary[0], ranged = c & 1 && g_items[1] && g_holds[1] && g_primary[1]; const char* first = c & 2 ? "none" : "sword"; const char* second = c & 4 ? "none" : "bow"; char want[700];
        sprintf(want, "refresh; base; MeleeWeaponCarried %d or 0; RangedWeaponCarried %d or 0; ConfiscatedMeleeWeaponDefName %s; ConfiscatedRangedWeaponDefName %s; PreviouslyWieldedMeleeWeaponDefName %s; PreviouslyWieldedRangedWeaponDefName %s; " TAIL,
            melee, ranged, first, second, c & 8 ? first : "axe", c & 16 ? second : "crossbow");
        g_words[0] = 0; g_alive = 0; Dirty(); Serialise(g_weapons, 0, g_context, 0x5b5b5b00); CHECK(strcmp(g_words, want) == 0 && g_alive == 0);
        CHECK(AT(long, g_weapons, 0x13c) == (g_dead[0] ? 0 : 0x9001) && AT(long, g_weapons, 0x14c) == (g_dead[1] ? 0 : 77) && g_weapons[0x13b] == 0x5b && g_weapons[0x140] == 0x5b && g_weapons[0x150] == 0x5b);
    }
    static const char* const loaded[2] = { "ab\0cd\0ef\0gh\0", "\0\0\0\0" };
    for (int k = 0; k < 2; ++k) {
        memset(g_weapons, 0x5b, sizeof g_weapons); g_saving = false; g_names = loaded[k]; g_words[0] = 0; g_alive = 0; Dirty(); Serialise(g_weapons, 0, g_context, 0x5b5b5b01);
        CHECK(strcmp(g_words, "refresh; base; MeleeWeaponCarried at 320; RangedWeaponCarried at 336; ConfiscatedMeleeWeaponDefName ; ConfiscatedRangedWeaponDefName ; PreviouslyWieldedMeleeWeaponDefName ; PreviouslyWieldedRangedWeaponDefName ; " TAIL) == 0 && g_alive == 0);
        for (int f = 0; f < 4; ++f) CHECK(AT(long, g_weapons, 0x160 + 4 * f) == (k ? 0x5b5b5b5b : ('a' + 2 * f) * 100 + 'b' + 2 * f));
        CHECK(AT(long, g_weapons, 0x170) == 0x5b5b5b5b && AT(long, g_weapons, 0x15c) == 0x5b5b5b5b);
    }
    puts("005c3a95_TEST PASS");
    return 0;
}
