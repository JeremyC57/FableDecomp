// Links the row's object: CAIStateGroup_ApprenticeHero::MoveToAppropriateDummy. The place and the distance go by the kind of the dummy (+0x1C); the creature walks there while the action goes on (4),
// until the group is stopped or the player uses these dummies.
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
#pragma comment(linker, "/alternatename:@Row@4=?MoveToAppropriateDummy@CAIStateGroup_ApprenticeHero@@IAE_NXZ")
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
static float g_random; static float g_limit;
extern "C" float __fastcall Random(unsigned long* seed, int, float limit) { CHECK(seed == &g_seed); g_limit = limit; return g_random; }
#pragma comment(linker, "/alternatename:?GFFloatRandom@@YIMMPAK@Z=@Random@12")
extern "C" { unsigned char Melee, Ranged, Will; }
#pragma comment(linker, "/alternatename:?PlayerUsingMeleeDummies@CTCAIScratchpad@@2_NA=_Melee")
#pragma comment(linker, "/alternatename:?PlayerUsingRangedDummies@CTCAIScratchpad@@2_NA=_Ranged")
#pragma comment(linker, "/alternatename:?PlayerUsingWillDummies@CTCAIScratchpad@@2_NA=_Will")
extern "C" const float* __fastcall Pos(const void* self) { return &At<float>(self, 0xE0); }       // the places of the things of this test stand at +0xE0
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@Pos@4")
static void Place(char* thing, float x, float y, float z) { At<float>(thing, 0xE0) = x; At<float>(thing, 0xE4) = y; At<float>(thing, 0xE8) = z; }
static bool Near(const float* p, float x, float y, float z) { double a = p[0] - x, b = p[1] - y, c = p[2] - z; bool near_by = a * a + b * b + c * c < 1e-6; if (!near_by) std::printf("(%g %g %g)\n", p[0], p[1], p[2]); return near_by; }
static void* g_found; static int g_steps, g_stopAt, g_useAt; static long g_end; static float g_distance;
extern "C" void* __fastcall Object(void* self, int, const char** name) { CHECK(self == g_self); Log("%s", *name); return g_found; }
#pragma comment(linker, "/alternatename:?GetObjectWithScriptName@CAIStateGroup_ApprenticeHero@@IAEPAVCThingGameObject@@ABVCCharString@@@Z=@Object@12")
extern "C" long __fastcall Move(void* self, int, long repeat, float x, float y, float z, float distance, bool* reached, long movement, bool a, bool b, bool c, const void* thing, bool d, float e)
{
    CHECK(self == g_self && repeat == 2 && x == 5 && y == 6 && z == 7 && reached != 0 && movement == 3 && a && !b && c && !thing && d && e == 0.0f); g_distance = distance; ++g_steps; Log("move");
    if (g_steps == g_useAt) *(At<long>(g_self, 0x1C) == 0 ? &Melee : At<long>(g_self, 0x1C) == 1 ? &Ranged : &Will) = 1; return g_steps < 3 ? 4 : g_end;
}
#pragma comment(linker, "/alternatename:?AIAction_MoveToPosProximity@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@VC3DVector@@MAA_NW4EMovementType@@_N44PBVCThing@@4M@Z=@Move@60")
extern "C" bool __fastcall Stopping(const void* self) { CHECK(self == g_self); return g_steps == g_stopAt; }
#pragma comment(linker, "/alternatename:?IsStopping@CAIStateGroupBase@@IBE_NXZ=@Stopping@4")
extern "C" void __fastcall Terminate(void* self) { CHECK(self == g_self); Log("end"); }
#pragma comment(linker, "/alternatename:?Terminate@CAIStateGroupBase@@QAEXXZ=@Terminate@4")
static char g_wrong[0x100];
static void Set(long kind)
{
    Group(); Component(g_thing, 0xAA, g_other); Place(g_other, 5, 6, 7); Place(g_wrong, 50, 60, 70); At<void*>(g_self, 0x18) = kind == 1 ? g_wrong : g_other; g_found = kind == 1 ? g_other : g_wrong; At<long>(g_self, 0x1C) = kind;
    Melee = Ranged = Will = 1; *(kind == 0 ? &Melee : kind == 1 ? &Ranged : &Will) = 0; g_random = 0.25f; g_limit = g_distance = -1; g_steps = 0; g_stopAt = g_useAt = 99; g_end = 2;
}
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: tables and copies
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=_Never")
int main()
{
    static const float limits[3] = { 0.5f, -1, 1 }, distances[3] = { 1.25f, 0, 2.25f }; long kind;
    for (kind = 0; kind < 3; ++kind) {
        const char* name = kind == 1 ? "RangedPractice " : ""; char expected[60];
        Set(kind); CHECK(Row(g_self)); std::sprintf(expected, "%smove move move ", name); EXPECT(expected); CHECK(g_limit == limits[kind] && g_distance == distances[kind] && g_strings == 0);
        Set(kind); Component(g_thing, 0xAA, 0); g_end = 1; CHECK(!Row(g_self)); EXPECT(expected); Set(kind); g_end = 3; CHECK(!Row(g_self)); EXPECT(expected);
        Set(kind); g_stopAt = 2; CHECK(!Row(g_self)); std::sprintf(expected, "%smove move end ", name); EXPECT(expected);
        Set(kind); g_useAt = 1; CHECK(!Row(g_self)); std::sprintf(expected, "%smove ", name); EXPECT(expected);
    }
    Set(1); g_found = 0; CHECK(!Row(g_self)); EXPECT("RangedPractice "); CHECK(g_strings == 0);
    Set(3); CHECK(!Row(g_self)); EXPECT(""); Set(-1); CHECK(!Row(g_self)); EXPECT("");
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0092a220_TEST PASS\n");
    return 0;
}
