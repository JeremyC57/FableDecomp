// Links the row's object: NCreatureMode::CModeRockTrollVulnerable::FrameUpdate. The count (+0x1C) runs down; when it is 0 and the main animation is finished, the creature recovers.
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
extern "C" void __fastcall Row(void* self);
#pragma comment(linker, "/alternatename:@Row@4=?FrameUpdate@CModeRockTrollVulnerable@NCreatureMode@@UAEXXZ")
static char g_self[0x140], g_thing[0x110], g_other[0x110]; static long g_map[5][2]; static void* g_table[160];
static void Wrong() { std::printf("unexpected virtual call\n"); std::exit(1); }
static void Component(char* thing, long type, const void* component)  // the thing has this component and those beside it in the list, or not (0): then the bits of all others are set
{
    int i; for (i = 0; i < 9; ++i) At<unsigned long>(thing, 0x20 + 4 * i) = component ? 0 : 0xFFFFFFFF; At<unsigned long>(thing, 0x20 + type / 32 * 4) ^= 1ul << type % 32;
    for (i = 0; i < 5; ++i) { g_map[i][0] = type - 2 + i; g_map[i][1] = (long)(g_table + i); } g_map[2][1] = (long)component; At<void*>(thing, 0x44) = g_map; At<void*>(thing, 0x48) = g_map + 4; At<void*>(thing, 0x4C) = g_map + 5;
}
static void Clear() { int i; std::memset(g_self, 0, sizeof g_self); std::memset(g_thing, 0, sizeof g_thing); std::memset(g_other, 0, sizeof g_other); for (i = 0; i < 160; ++i) g_table[i] = (void*)Wrong; At<void*>(g_self, 0) = g_table; }
extern "C" void __fastcall Frame(void* self) { CHECK(self == g_self); Log("frame"); }
#pragma comment(linker, "/alternatename:?FrameUpdate@CModeBase@CTCCreatureModeManager@@UAEXXZ=@Frame@4")
static char g_complex[4], g_animate[0x60];
extern "C" void* __fastcall Animation(void* self) { CHECK(self == g_complex); return g_animate; }
#pragma comment(linker, "/alternatename:?GetAnimation@CTCAnimationComplex@@QAEAAVCAnimateThing@@XZ=@Animation@4")
static void Finished(int how) { At<long>(g_animate, 4) = 11; At<long>(g_animate, 8) = how == 1 ? 11 : 12; At<char>(g_animate, 0x51) = how == 2 ? 2 : ~2; }  // 1: at its end, 2: its flag, 0: not
extern "C" void __fastcall Recover(void* self) { CHECK(self == g_self); Log("recover"); }
#pragma comment(linker, "/alternatename:?Recover@CModeRockTrollVulnerable@NCreatureMode@@AAEXXZ=@Recover@4")
int main()
{
    int how; Clear(); At<void*>(g_self, 4) = g_thing; Component(g_thing, 0x5A, g_complex);
    for (how = 0; how < 3; ++how) {
        Finished(how); At<long>(g_self, 28) = 2;
        Row(g_self); EXPECT("frame "); CHECK(At<long>(g_self, 28) == 1);
        Row(g_self); if (how) EXPECT("recover frame "); else EXPECT("frame "); CHECK(At<long>(g_self, 28) == 0);
        Row(g_self); if (how) EXPECT("recover frame "); else EXPECT("frame "); CHECK(At<long>(g_self, 28) == 0);
        At<long>(g_self, 28) = -1; Row(g_self); if (how) EXPECT("recover frame "); else EXPECT("frame "); CHECK(At<long>(g_self, 28) == -2);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("008e0990_TEST PASS\n");
    return 0;
}
