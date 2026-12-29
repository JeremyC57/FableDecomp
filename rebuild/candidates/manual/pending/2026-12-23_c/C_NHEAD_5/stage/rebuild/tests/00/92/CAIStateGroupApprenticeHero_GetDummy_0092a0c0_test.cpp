// Links the row's object: CAIStateGroup_ApprenticeHero::GetDummy. From a random kind on the three kinds of dummies are tried: one that the player does not use and that stands on the map becomes PDummy (+0x18).
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
static char g_log[8192];                                             // what the row called, in order
static void Log(const char* format, ...) { va_list v; va_start(v, format); std::vsprintf(g_log + std::strlen(g_log), format, v); va_end(v); std::strcat(g_log, " "); }
#define EXPECT(text) do { if (std::strcmp(g_log, text)) { if (++g_bad < 20) std::printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, text); } g_log[0] = 0; } while (0)
extern "C" bool __fastcall Row(void* self);
#pragma comment(linker, "/alternatename:@Row@4=?GetDummy@CAIStateGroup_ApprenticeHero@@IAE_NXZ")
static char g_self[0x140], g_thing[0x110], g_other[0x110]; static long g_map[5][2]; static void* g_table[160];
static void Wrong() { std::printf("unexpected virtual call\n"); std::exit(1); }
static void Component(char* thing, long type, const void* component)  // the thing has this component and those beside it in the list, or not (0): then the bits of all others are set
{
    int i; for (i = 0; i < 9; ++i) At<unsigned long>(thing, 0x20 + 4 * i) = component ? 0 : 0xFFFFFFFF; At<unsigned long>(thing, 0x20 + type / 32 * 4) ^= 1ul << type % 32;
    for (i = 0; i < 5; ++i) { g_map[i][0] = type - 2 + i; g_map[i][1] = (long)(g_table + i); } g_map[2][1] = (long)component; At<void*>(thing, 0x44) = g_map; At<void*>(thing, 0x48) = g_map + 4; At<void*>(thing, 0x4C) = g_map + 5;
}
static void Clear() { int i; std::memset(g_self, 0, sizeof g_self); std::memset(g_thing, 0, sizeof g_thing); std::memset(g_other, 0, sizeof g_other); for (i = 0; i < 160; ++i) g_table[i] = (void*)Wrong; At<void*>(g_self, 0) = g_table; }
static char g_brain[0x20];
static void Group() { Clear(); std::memset(g_brain, 0, sizeof g_brain); At<void*>(g_self, 4) = g_brain; At<void*>(g_brain, 0x18) = g_thing; }        // the state group, its brain and the brain's creature
static int g_strings = 0;                                             // how many strings live; a string of this test holds the pointer to its text
extern "C" void* __fastcall MakeString(const char** self, int, const char* text, long length) { CHECK(length == -1); *self = text; ++g_strings; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
extern "C" void __fastcall FreeString(const char** self) { --g_strings; *self = "freed"; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
static unsigned long g_seed;
extern "C" unsigned long* __fastcall Seed(const void* self) { CHECK(self == g_self); return &g_seed; }
#pragma comment(linker, "/alternatename:?GetPWorldSeed@CAIStateGroupBase@@IBEPAKXZ=@Seed@4")
static unsigned long g_random; static int g_draws;
extern "C" long __fastcall Rotate(unsigned long x) { CHECK(x == 1000ul * 0x24A1 + 0x24DF && g_seed == x); ++g_draws; return g_random; }
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=@Rotate@4")
extern "C" { unsigned char Melee, Ranged, Will; }
#pragma comment(linker, "/alternatename:?PlayerUsingMeleeDummies@CTCAIScratchpad@@2_NA=_Melee")
#pragma comment(linker, "/alternatename:?PlayerUsingRangedDummies@CTCAIScratchpad@@2_NA=_Ranged")
#pragma comment(linker, "/alternatename:?PlayerUsingWillDummies@CTCAIScratchpad@@2_NA=_Will")
static int g_there; static char g_dummies[3];                         // the kinds that stand on the map, a bit each
extern "C" void* __fastcall Object(void* self, int, const char** name)
{
    int k = std::strcmp(*name, "MeleePractice") == 0 ? 0 : std::strcmp(*name, "SkillTarget") == 0 ? 1 : std::strcmp(*name, "WillDummy") == 0 ? 2 : 3; CHECK(self == g_self && k < 3 && At<void*>(g_self, 0x18) == 0); Log("%d", k); return g_there >> k & 1 ? g_dummies + k : 0;
}
#pragma comment(linker, "/alternatename:?GetObjectWithScriptName@CAIStateGroup_ApprenticeHero@@IAEPAVCThingGameObject@@ABVCCharString@@@Z=@Object@12")
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: tables and copies
#pragma comment(linker, "/alternatename:?Terminate@CAIStateGroupBase@@QAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?IsStopping@CAIStateGroupBase@@IBE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?AIAction_MoveToPosProximity@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@VC3DVector@@MAA_NW4EMovementType@@_N44PBVCThing@@4M@Z=_Never")
#pragma comment(linker, "/alternatename:?GFFloatRandom@@YIMMPAK@Z=_Never")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=_Never")
int main()
{
    int start, used, i, scratchpad;
    for (scratchpad = 0; scratchpad < 2; ++scratchpad) for (start = 0; start < 6; ++start) for (used = 0; used < 8; ++used) for (g_there = 0; g_there < 8; ++g_there) {
        char expected[20] = ""; int found = -1, kind = 0; bool result;
        for (i = 0; i < 3 && found < 0; ++i) { kind = (start + i) % 3; if (used >> kind & 1) continue; std::sprintf(expected + std::strlen(expected), "%d ", kind); if (g_there >> kind & 1) found = kind; }
        Group(); Component(g_thing, 0xAA, scratchpad ? g_other : 0); At<void*>(g_self, 0x18) = g_other; At<long>(g_self, 0x1C) = 9; g_seed = 1000; g_random = start == 5 ? 0x80000003 : start; g_draws = 0;      // 0x80000003 % 3 = 2
        Melee = used & 1; Ranged = used >> 1 & 1; Will = used >> 2 & 1;
        result = Row(g_self); EXPECT(expected); CHECK(result == (found >= 0)); CHECK(At<void*>(g_self, 0x18) == (found < 0 ? 0 : g_dummies + found)); CHECK(At<long>(g_self, 0x1C) == kind); CHECK(g_draws == 1 && g_seed == g_random && g_strings == 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0092a0c0_TEST PASS\n");
    return 0;
}
