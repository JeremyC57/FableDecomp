// Links the row's object: CTCStealth::IsAvailableToPerformStealthAttack. Expected: what the weapon in the primary slot says about the target; no without a carrying component, a thing in the slot, a living one (+0x91) or a weapon component.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
extern "C" bool __fastcall Row(const void* self, int, const void* target);
#pragma comment(linker, "/alternatename:@Row@12=?IsAvailableToPerformStealthAttack@CTCStealth@@QBE_NABVCThing@@@Z")
struct Pair { long Id; void* Tc; };
struct Thing { char Data[0x240]; Pair Map[12]; };                    // the parts of CThing the row reads: the component bits (+0x20) and the sorted component map (+0x44)
static void Init(Thing& t) { std::memset(&t, 0, sizeof t); At<Pair*>(&t, 0x44) = At<Pair*>(&t, 0x48) = t.Map; At<Pair*>(&t, 0x4C) = t.Map + 12; }
static void Give(Thing& t, long id, void* tc)
{
    Pair* p = At<Pair*>(&t, 0x48); for (; p > t.Map && p[-1].Id > id; --p) *p = p[-1];
    p->Id = id; p->Tc = tc; ++At<Pair*>(&t, 0x48); At<long>(&t, 0x20 + id / 32 * 4) |= 1L << id % 32;
}
static void Hole(Thing& t, long id, void* next, void* behind)        // the bit of id is set, the map has only id + 1: the search ends behind the last pair
{ Give(t, id + 1, next); At<long>(&t, 0x20 + id / 32 * 4) |= 1L << id % 32; At<Pair*>(&t, 0x48)->Tc = behind; }
static Thing g_hero, g_weapon; static long g_self[4], g_carrying, g_weaponTC, g_wrong, g_target; static void* g_slot; static bool g_can; static int g_asked;
#pragma comment(linker, "/alternatename:?GetThingInPrimarySlot@CTCCarrying@@QBEPAVCThing@@XZ=@Slot@4")
extern "C" void* __fastcall Slot(const void* self) { CHECK(self == &g_carrying); return g_slot; }
#pragma comment(linker, "/alternatename:?IsCapableOfStealthAttackBy@CTCWeapon@@QBE_NABVCThing@@@Z=@Capable@12")
extern "C" bool __fastcall Capable(const void* self, int, const void* target) { CHECK(self == &g_weaponTC && target == &g_target); ++g_asked; return g_can; }
static void Set(bool carrying, bool weapon)
{
    Init(g_hero); Init(g_weapon); g_self[1] = (long)&g_hero; g_slot = &g_weapon; g_asked = 0;
    for (long i = 1; i < 6; ++i) { Give(g_hero, 0x46 - i, &g_wrong); Give(g_hero, 0x46 + i, &g_wrong); Give(g_weapon, 0x48 - i, &g_wrong); Give(g_weapon, 0x48 + i, &g_wrong); }
    if (carrying) Give(g_hero, 0x46, &g_carrying); if (weapon) Give(g_weapon, 0x48, &g_weaponTC);
}
int main()
{
    for (int i = 0; i < 2; ++i) {
        g_can = i != 0; Set(true, true); At<char>(&g_weapon, 0x91) = (char)~1; CHECK(Row(g_self, 0, &g_target) == g_can); CHECK(g_asked == 1);
        Set(false, true); CHECK(!Row(g_self, 0, &g_target)); Set(true, false); CHECK(!Row(g_self, 0, &g_target)); CHECK(g_asked == 0);
        Set(true, true); g_slot = 0; CHECK(!Row(g_self, 0, &g_target)); Set(true, true); At<char>(&g_weapon, 0x91) = 1; CHECK(!Row(g_self, 0, &g_target)); CHECK(g_asked == 0);
    }
    Init(g_hero); Hole(g_hero, 0x46, &g_wrong, &g_carrying); Init(g_weapon); Hole(g_weapon, 0x48, &g_wrong, &g_weaponTC); g_slot = &g_weapon; g_asked = 0; CHECK(Row(g_self, 0, &g_target)); CHECK(g_asked == 1);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00747790_TEST PASS\n");
    return 0;
}
// Everything else that the object names: never reached.
