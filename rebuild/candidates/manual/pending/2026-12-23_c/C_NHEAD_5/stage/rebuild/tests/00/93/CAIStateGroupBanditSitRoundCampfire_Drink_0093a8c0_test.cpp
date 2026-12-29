// Links the row's object: CAIStateGroup_BanditSitRoundCampfire::Drink. The bandit drinks for 5 to 10 seconds, the bottle in the right hand is destroyed and its drunkenness (component 0xC3, +0x10) rises with the frames,
// up to 2.5.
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
#pragma comment(linker, "/alternatename:@Row@4=?Drink@CAIStateGroup_BanditSitRoundCampfire@@AAE_NXZ")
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
extern "C" void __fastcall Destroy(void* self, int, const char** slot) { CHECK(self == g_self); Log("destroy:%s", *slot); }
#pragma comment(linker, "/alternatename:?DestroyItem@CAIStateGroupBase@@IAEXABVCCharString@@@Z=@Destroy@12")
static void* g_action; static long g_result; static bool g_second;
extern "C" void __fastcall Sheathe(void* self) { CHECK(self == g_thing); Log("sheathe"); }
#pragma comment(linker, "/alternatename:?SheatheAllWeapons@CThingCreatureBase@@QAEXXZ=@Sheathe@4")
extern "C" void* __fastcall Into(void* self, int, void* creature, const char** into, const char** loop, const char** out, float time, bool a, long b, long c)
{ CHECK(creature == g_thing && !a && b == 0 && c == 0); Log("%s %s %s %g of %g", *into, *loop, *out, time, g_limit); At<const char*>(self, 0xBC) = *loop; At<const char*>(self, 0xC0) = *out; g_strings += 2; return g_action = self; }     // the action holds two strings
#pragma comment(linker, "/alternatename:??0CCreatureAction_PlayIntoLoopOutOfAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@11M_NJJ@Z=@Into@40")
extern "C" long __fastcall Perform(void* self, int, const void* action, bool flag) { CHECK(self == g_self && action == g_action && !flag); return g_second ? 2 : g_result; }
#pragma comment(linker, "/alternatename:?AIAction_PerformActionAndWait@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCreatureActionBase@@_N@Z=@Perform@16")
extern "C" void __fastcall ActionGone(void* self) { CHECK(self == g_action && std::strcmp(At<const char*>(self, 0xBC), "freed") == 0 && std::strcmp(At<const char*>(self, 0xC0), "freed") == 0); Log("gone"); g_second = false; }
#pragma comment(linker, "/alternatename:??1CCreatureActionBase@@UAE@XZ=@ActionGone@4")
static long g_frame;
extern "C" long __fastcall Now() { g_frame += 40; return g_frame; }
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@Now@0")
extern "C" { float PerFrame = 0.025f; }
#pragma comment(linker, "/alternatename:?DrunkennessDeltaPerFrameOfDrinking@CTCDrunkenness@@0MB=_PerFrame")
int main()
{
    static char drunk[0x20]; const char* all = "sheathe ST_SITTING_TAKE_BOTTLE_FROM_POCKET ST_SITTING_DRINKING_LOOP ST_SITTING_THROW_BOTTLE_AWAY 7.5 of 5 gone destroy:CARRY_SLOT_RIGHT_HAND "; Group(); g_random = 2.5f; g_second = false;
    for (g_result = 0; g_result < 5; ++g_result) {
        Component(g_thing, 0xC3, drunk); At<float>(drunk, 0x10) = 0.5f; CHECK(Row(g_self) == (g_result == 2)); EXPECT(all); CHECK(g_strings == 0 && At<float>(drunk, 0x10) > 1.4999f && At<float>(drunk, 0x10) < 1.5001f);
        At<float>(drunk, 0x10) = 1.6f; Row(g_self); EXPECT(all); CHECK(At<float>(drunk, 0x10) == 2.5f);
        At<float>(drunk, 0x10) = 1.0f; Component(g_thing, 0xC3, 0); CHECK(Row(g_self) == (g_result == 2)); EXPECT(all); CHECK(At<float>(drunk, 0x10) == 1.0f && g_strings == 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0093a8c0_TEST PASS\n");
    return 0;
}
