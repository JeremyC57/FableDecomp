// Links the row's object: CTCWeapon::IsUsableBy. Expected: no for a thing whose type flag 8 is not set; yes for a thing of type 1, while the editor is active, and for a hero without experience; else the weapon class decides: unarmed, light and projectile yes, heavy (2) with the berserk component or a valid ability for heavy weapons, others no.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
extern "C" bool __fastcall Row(const void* self, int, const void* thing);
#pragma comment(linker, "/alternatename:@Row@12=?IsUsableBy@CTCWeapon@@QBE_NABVCThing@@@Z")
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
static Thing g_hero; static char g_self[8], g_main[4], g_experience[4], g_wrong[4], g_heroDef[0x200]; static void* g_mainTable[16]; static bool g_editor, g_able; static long g_class; static void* g_expected;
static bool __fastcall IsEditor(const void* self) { CHECK(self == g_main); return g_editor; }
#pragma comment(linker, "/alternatename:?PeekComponent@CTCBase@@IBEABVCMainGameComponent@@XZ=@Main@4")
extern "C" const void* __fastcall Main(const void* self) { CHECK(self == g_self); return g_main; }
#pragma comment(linker, "/alternatename:?GetHeroCombatDef@CThingPlayerCreature@@QBEABVCHeroCombatDef@@XZ=@HeroDef@4")
extern "C" const void* __fastcall HeroDef(const void* self) { CHECK(self == &g_hero); return g_heroDef; }
#pragma comment(linker, "/alternatename:?GetWeaponClass@CTCWeapon@@QBE?AW4EWeaponClass@@XZ=@WeaponClass@4")
extern "C" long __fastcall WeaponClass(const void* self) { CHECK(self == g_self); return g_class; }
#pragma comment(linker, "/alternatename:?IsValid@CHeroAbilityStatPackage@@QBE_NABVCTCHeroExperience@@@Z=@Able@12")
extern "C" bool __fastcall Able(const void* self, int, const void* experience) { CHECK(self == g_heroDef + 0x13C && experience == g_expected); return g_able; }
static void Set(bool usable, bool type1, bool experience)
{
    Init(g_hero); At<char>(&g_hero, 0x10) = type1 ? 1 : 2; At<long>(&g_hero, 0x20) = 0; if (usable) At<char>(&g_hero, 0x6C) = 8; else At<char>(&g_hero, 0x6C) = (char)~8;
    if (!experience) At<long>(&g_hero, 0x2C) = ~0x100;
    if (experience) { Give(g_hero, 0x67, g_wrong); Give(g_hero, 0x68, g_experience); Give(g_hero, 0x69, g_wrong); Give(g_hero, 0x6C, g_wrong); } g_expected = g_experience;
}
int main()
{
    int flag; At<void*>(g_main, 0) = g_mainTable; g_mainTable[9] = (void*)IsEditor; g_editor = false; g_class = 2; g_able = false;
    for (flag = 0; flag < 2; ++flag) {
        Set(false, flag != 0, true); CHECK(!Row(g_self, 0, &g_hero));
        Set(true, true, true); CHECK(Row(g_self, 0, &g_hero));
        g_editor = true; Set(true, false, true); CHECK(Row(g_self, 0, &g_hero)); g_editor = false;
        Set(true, false, false); CHECK(Row(g_self, 0, &g_hero));
        for (g_class = -1; g_class < 8; ++g_class) for (int able = 0; able < 2; ++able) {
            g_able = able != 0; Set(true, false, true); if (flag) At<long>(&g_hero, 0x30) |= 0x10; else At<long>(&g_hero, 0x30) |= ~0x10;
            CHECK(Row(g_self, 0, &g_hero) == (g_class == 0 || g_class == 1 || g_class == 3 || g_class == 2 && (flag || able)));
        }
    }
    g_class = 2; g_able = true; Set(true, false, false); Hole(g_hero, 0x68, g_wrong, g_experience); CHECK(Row(g_self, 0, &g_hero));
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("005dab10_TEST PASS\n");
    return 0;
}
// Everything else that the object names: never reached.
