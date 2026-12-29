// Links the row's object: CAIStateGroup_GoToPub::TellStory plays the three TELLING_STORY animations for a random whole number of seconds below 10 and gives the answer of PlayAnims.
// The table (+0x24, component 0xB8) knows that someone talks (+0x44) while they run, not before the row and not after it; nothing else of the table changes.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
static char g_self[0x140], g_thing[0x110], g_other[0x110]; static long g_map[5][2]; static void* g_table[160];
static void Wrong() { std::printf("unexpected virtual call\n"); std::exit(1); }
static void Component(char* thing, long type, const void* component)  // the thing has this component and those beside it in the list, or not (0): then the bits of all others are set
{
    int i; for (i = 0; i < 9; ++i) At<unsigned long>(thing, 0x20 + 4 * i) = component ? 0 : 0xFFFFFFFF; At<unsigned long>(thing, 0x20 + type / 32 * 4) ^= 1ul << type % 32;
    for (i = 0; i < 5; ++i) { g_map[i][0] = type - 2 + i; g_map[i][1] = (long)(g_table + i); } g_map[2][1] = (long)component; At<void*>(thing, 0x44) = g_map; At<void*>(thing, 0x48) = g_map + 4; At<void*>(thing, 0x4C) = g_map + 5;
}
static void Clear() { int i; std::memset(g_self, 0, sizeof g_self); std::memset(g_thing, 0, sizeof g_thing); std::memset(g_other, 0, sizeof g_other); for (i = 0; i < 160; ++i) g_table[i] = (void*)Wrong; At<void*>(g_self, 0) = g_table; }
static unsigned char g_table_tc[0x60];
extern "C" void* __fastcall Item(const void* self) { return At<void*>(self, 4); }       // the object that an intelligent pointer holds
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@4")
static int g_strings = 0;                                             // how many strings live; a string of this test holds the pointer to its text
extern "C" void* __fastcall MakeString(const char** self, int, const char* text, long length) { CHECK(length == -1); *self = text; ++g_strings; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
static const char g_freed[] = "freed";                                  // no string is freed twice
extern "C" void __fastcall FreeString(const char** self) { CHECK(*self != g_freed); --g_strings; *self = g_freed; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
static unsigned long g_seed;
extern "C" unsigned long* __fastcall Seed(const void* self) { CHECK(self == g_self); return &g_seed; }
#pragma comment(linker, "/alternatename:?GetPWorldSeed@CAIStateGroupBase@@IBEPAKXZ=@Seed@4")
static unsigned long g_random; static int g_draws;
extern "C" long __fastcall Rotate(unsigned long x) { CHECK(x == 1000ul * 0x24A1 + 0x24DF && g_seed == x); ++g_draws; return g_random; }
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=@Rotate@4")
static const char *g_into, *g_loop, *g_out; static float g_amount; static int g_plays, g_result;
extern "C" int __fastcall Play(void* self, int, const char** into, const char** loop, const char** out, float amount)
{ CHECK(self == g_self && g_strings == 3 && g_table_tc[0x44] == 1); g_into = *into; g_loop = *loop; g_out = *out; g_amount = amount; ++g_plays; return g_result; }
#pragma comment(linker, "/alternatename:?PlayAnims@CAIStateGroup_GoToPub@@IAE_NABVCCharString@@00M@Z=@Play@24")
static void Told(const char* into, const char* loop, const char* out) { CHECK(g_plays == 1 && !std::strcmp(g_into, into) && !std::strcmp(g_loop, loop) && !std::strcmp(g_out, out) && g_strings == 0); }
static const unsigned long g_words[] = { 0, 1, 4, 5, 9, 10, 19, 20, 27, 39, 99, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFB, 0xFFFFFFFF }; enum { WORDS = sizeof g_words / sizeof g_words[0] };
extern "C" int __fastcall Row(void* self);
#pragma comment(linker, "/alternatename:@Row@4=?TellStory@CAIStateGroup_GoToPub@@IAE_NXZ")
static void Pattern() { char below[512]; std::memset(below, 0x5A, sizeof below); }       // the stack that the row uses next holds no old value
static int Run() { g_plays = 0; Pattern(); return Row(g_self) & 0xFF; }
int main()
{
    for (int i = 0; i < WORDS; ++i) for (int answer = 0; answer < 2; ++answer) for (int before = 0; before < 2; ++before) {
        Clear(); At<void*>(g_self, 0x28) = g_other; Component(g_other, 0xB8, g_table_tc); std::memset(g_table_tc, 0x33, sizeof g_table_tc); g_table_tc[0x44] = (unsigned char)before;
        g_seed = 1000; g_random = g_words[i]; g_draws = 0; g_result = answer ? 0xFFFFFF01 : 0xFFFFFF00;
        CHECK(Run() == answer); Told("TELLING_STORY_INTO", "TELLING_STORY_LOOP", "TELLING_STORY_OUTOF");
        CHECK(g_draws == 1 && g_seed == g_words[i] && g_amount == (float)(g_words[i] % 10));
        for (int k = 0; k < (int)sizeof g_table_tc; ++k) CHECK(g_table_tc[k] == (k == 0x44 ? 0 : 0x33));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0094a2b0_TEST PASS\n");
    return 0;
}
