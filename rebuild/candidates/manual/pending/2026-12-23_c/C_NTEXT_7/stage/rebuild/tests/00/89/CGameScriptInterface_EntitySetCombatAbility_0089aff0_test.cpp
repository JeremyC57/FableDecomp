// Behaviour test for 0x0089AFF0: CGameScriptInterface::EntitySetCombatAbility(const CScriptThing&, float) const -- the chance to block with light weapons for the combat component (kind 0x30) of a living thing
// No thing, a dead thing, a thing without that component.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned char g_thing[0x100]; static long g_map[8][2]; static char g_part[8];                    // the map of components at +0x44: kind and component, in the order of the kinds
static void Components(int count, const long* kinds) { memset(g_thing, 0, sizeof g_thing); for (int i = 0; i < count; ++i) { g_map[i][0] = kinds[i]; g_map[i][1] = (long)&g_part[i]; At<unsigned long>(g_thing, 0x20 + (kinds[i] >> 5) * 4) |= 1UL << (kinds[i] & 31); } At<void*>(g_thing, 0x44) = g_map; At<void*>(g_thing, 0x48) = g_map + count; At<void*>(g_thing, 0x4C) = g_map + 8; At<bool>(g_thing, 0x50) = true; }
static void Behind(long kind, int count) { At<unsigned long>(g_thing, 0x20 + (kind >> 5) * 4) |= 1UL << (kind & 31); g_map[count][0] = kind; g_map[count][1] = (long)&g_part[count]; }      // the flag without a component: the code then takes the entry behind the last
static void OthersToo(long kind, long kind2) { memset(g_thing + 0x20, 0xFF, 36); At<unsigned long>(g_thing, 0x20 + (kind >> 5) * 4) &= ~(1UL << (kind & 31)); At<unsigned long>(g_thing, 0x20 + (kind2 >> 5) * 4) &= ~(1UL << (kind2 & 31)); }      // the flags of all kinds but these two
static int PartOf(const void* p) { return (int)((const char*)p - g_part); }

extern "C" void __fastcall Function(const void* self, void*, void* script_thing, float ability);
#pragma comment(linker, "/alternatename:@Function@16=?EntitySetCombatAbility@CGameScriptInterface@@UBEXABVCScriptThing@@M@Z")
static void* g_table[12]; static void** g_script = g_table; static bool g_there; static float g_chance; static long g_class;
static void __fastcall Wrong() { CHECK(!"wrong slot"); }
static void* __fastcall GetThing(void* self) { CHECK(self == &g_script); Log("thing"); return g_there ? g_thing : 0; }
extern "C" void __fastcall SetChance(void* self, void*, float chance, long weapon_class) { CHECK(g_map[PartOf(self)][0] == 0x30); g_chance = chance; g_class = weapon_class; Log("set"); }
#pragma comment(linker, "/alternatename:?SetBlockPercentageChance@CTCCombat@@QAEXMW4EWeaponClass@@@Z=@SetChance@16")
int main()
{
    for (int i = 0; i < 11; ++i) g_table[i] = (void*)Wrong; g_table[11] = (void*)GetThing;
    static const long with[] = { 4, 0x2F, 0x30, 0x31, 0x68 }, without[] = { 4, 0x2F, 0x31, 0x50, 0x68 };
    for (int has = 0; has < 2; ++has) for (int flags = 0; flags < 256; ++flags) { Components(5, has ? with : without); g_thing[0x91] = (unsigned char)flags; g_there = true; g_chance = 0; g_class = 0; Function(0, 0, &g_script, 0.375f); EXPECT(has && !(flags & 1) ? "thing set " : "thing "); if (has && !(flags & 1)) CHECK(g_chance == 0.375f && g_class == 1); }
    Components(5, without); Behind(0x30, 5); Function(0, 0, &g_script, 0.5f); EXPECT("thing set "); CHECK(g_chance == 0.5f); Components(5, without); OthersToo(0x30, 0x30); Function(0, 0, &g_script, 0.5f); EXPECT("thing ");
    g_there = false; Function(0, 0, &g_script, 1.0f); EXPECT("thing ");
    printf(g_fails ? "0089aff0_TEST FAIL\n" : "0089aff0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
