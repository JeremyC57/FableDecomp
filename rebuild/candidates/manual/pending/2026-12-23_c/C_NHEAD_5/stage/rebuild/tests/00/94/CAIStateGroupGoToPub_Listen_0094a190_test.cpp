// Links the row's object: CAIStateGroup_GoToPub::Listen plays the three LISTENING animations, the middle one once, and gives the answer of PlayAnims.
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
static int g_strings = 0;                                             // how many strings live; a string of this test holds the pointer to its text
extern "C" void* __fastcall MakeString(const char** self, int, const char* text, long length) { CHECK(length == -1); *self = text; ++g_strings; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
static const char g_freed[] = "freed";                                  // no string is freed twice
extern "C" void __fastcall FreeString(const char** self) { CHECK(*self != g_freed); --g_strings; *self = g_freed; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
static const char *g_into, *g_loop, *g_out; static long g_amount; static int g_plays, g_result;
extern "C" int __fastcall Play(void* self, int, const char** into, const char** loop, const char** out, long amount)
{ CHECK(self == g_self && g_strings == 3); g_into = *into; g_loop = *loop; g_out = *out; g_amount = amount; ++g_plays; return g_result; }
#pragma comment(linker, "/alternatename:?PlayAnims@CAIStateGroup_GoToPub@@IAE_NABVCCharString@@00J@Z=@Play@24")
static void Told(const char* into, const char* loop, const char* out) { CHECK(g_plays == 1 && !std::strcmp(g_into, into) && !std::strcmp(g_loop, loop) && !std::strcmp(g_out, out) && g_strings == 0); }
extern "C" int __fastcall Row(void* self);
#pragma comment(linker, "/alternatename:@Row@4=?Listen@CAIStateGroup_GoToPub@@IAE_NXZ")
static void Pattern() { char below[512]; std::memset(below, 0x5A, sizeof below); }       // the stack that the row uses next holds no old value
static int Run() { g_plays = 0; Pattern(); return Row(g_self) & 0xFF; }
int main()
{
    Clear();
    for (int answer = 0; answer < 2; ++answer) {
        g_result = answer ? 0xFFFFFF01 : 0xFFFFFF00;
        CHECK(Run() == answer); Told("LISTENING_INTO", "LISTENING_LOOP", "LISTENING_OUTOF"); CHECK(g_amount == 1);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0094a190_TEST PASS\n");
    return 0;
}
