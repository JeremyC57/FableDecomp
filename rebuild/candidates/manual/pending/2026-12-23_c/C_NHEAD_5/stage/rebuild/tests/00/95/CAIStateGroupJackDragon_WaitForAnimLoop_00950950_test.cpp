// Links the row's object: CAIStateGroup_JackDragon::WaitForAnimLoop. Waits until the animation is complete (99.5 percent, +0x1C) and the time in seconds is over; if the enemy (+0x14) is gone or dead, or the group stops, the group ends.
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
extern "C" void __fastcall Row(void* self, int, float seconds);
#pragma comment(linker, "/alternatename:@Row@12=?WaitForAnimLoop@CAIStateGroup_JackDragon@@AAEXM@Z")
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
extern "C" void* __fastcall Item(const void* self) { return At<void*>(self, 4); }       // the object that an intelligent pointer holds
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@4")
static char g_complex[4], g_animate[0x60];
extern "C" void* __fastcall Animation(void* self) { CHECK(self == g_complex); return g_animate; }
#pragma comment(linker, "/alternatename:?GetAnimation@CTCAnimationComplex@@QAEAAVCAnimateThing@@XZ=@Animation@4")
static void Finished(int how) { At<long>(g_animate, 4) = 11; At<long>(g_animate, 8) = how == 1 ? 11 : 12; At<char>(g_animate, 0x51) = how == 2 ? 2 : ~2; }  // 1: at its end, 2: its flag, 0: not
extern "C" { long ConstantFPS = 30; }
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_ConstantFPS")
static char g_world[4]; static long g_frame, g_start; static int g_turns, g_stopAt, g_goneAt, g_deadAt; static int g_fullAt;
extern "C" void* __fastcall World(const void* self) { CHECK(self == g_self); return g_world; }
#pragma comment(linker, "/alternatename:?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ=@World@4")
extern "C" long __fastcall Now() { return g_frame; }
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@Now@0")
extern "C" long __fastcall Nothing(void* self)
{
    CHECK(self == g_self); ++g_turns; ++g_frame; At<float>(g_animate, 0x1C) = g_turns == g_fullAt ? 0.995f : g_turns > g_fullAt ? 1.0f : 0.9949f;
    if (g_turns == g_goneAt) At<void*>(g_self, 0x18) = 0; if (g_turns == g_deadAt) At<char>(g_other, 0x91) = 1; return 2;
}
#pragma comment(linker, "/alternatename:?AIAction_DoNothing@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@XZ=@Nothing@4")
extern "C" bool __fastcall Stopping(const void* self) { CHECK(self == g_self); return g_turns == g_stopAt; }
#pragma comment(linker, "/alternatename:?IsStopping@CAIStateGroupBase@@IBE_NXZ=@Stopping@4")
extern "C" void __fastcall Terminate(void* self) { CHECK(self == g_self); Log("end"); }
#pragma comment(linker, "/alternatename:?Terminate@CAIStateGroupBase@@QAEXXZ=@Terminate@4")
static void Try(float seconds, int fullAt, int turns, const char* expected, int stopAt = 0, int goneAt = 0, int deadAt = 0)
{
    Group(); Component(g_thing, 0x5A, g_complex); At<void*>(g_self, 0x18) = g_other; At<char>(g_other, 0x91) = ~1; g_frame = 1000; g_turns = 0; g_fullAt = fullAt; g_stopAt = stopAt; g_goneAt = goneAt; g_deadAt = deadAt;
    Row(g_self, 0, seconds); EXPECT(expected); CHECK(g_turns == turns);
}
int main()
{
    Try(0.0f, 1, 1, ""); Try(0.0f, 9, 9, ""); Try(2.0f, 9, 60, ""); Try(2.0f, 100, 100, ""); Try(2.0f, 60, 60, ""); Try(0.5f, 14, 15, ""); Try(-1.0f, 3, 3, "");
    Try(2.0f, 9, 20, "end ", 20); Try(2.0f, 9, 20, "end ", 0, 20); Try(2.0f, 9, 20, "end ", 0, 0, 20); Try(0.0f, 1, 1, "end ", 1);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00950950_TEST PASS\n");
    return 0;
}
