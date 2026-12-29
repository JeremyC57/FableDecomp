// Links the row's object: CAIStateGroup_GoToPub::PlayAnims with a time in seconds. The first animation, the loop, the last one; a step that does not come to its end (2) gives false, and once the game at the table
// (+0x24, component 0xCF, +0x20) is on the rest is left out and the answer is true. As in Fable.exe the loop runs while the frame is LATER than the end: with a time above 0 it never runs;
// the test shows both, and gives negative times to see the loop at work.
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
extern "C" bool __fastcall Row(void* self, int, const char** into, const char** loop, const char** out, float seconds);
#pragma comment(linker, "/alternatename:@Row@24=?PlayAnims@CAIStateGroup_GoToPub@@IAE_NABVCCharString@@00M@Z")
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
static char g_game[0x24]; static const char *g_into = "into", *g_loop = "loop", *g_out = "out"; static void* g_action; static int g_step, g_failAt, g_playAt; static long g_bad_result;
extern "C" void* __fastcall MakeAction(void* self, int, void* creature, const char** name, const long* sound, bool a, bool b, bool c, long d, long e)
{ CHECK(creature == g_thing && sound[0] == 0 && sound[1] == 0 && !a && b && !c && d == 0 && e == 0); Log("%s", *name); g_action = self; return self; }
#pragma comment(linker, "/alternatename:??0CCreatureAction_PlayAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@ABVCSoundPair@@_N33JJ@Z=@MakeAction@40")
static long Step() { ++g_step; g_game[0x20] = g_step >= g_playAt; return g_step == g_failAt ? g_bad_result : 2; }
extern "C" long __fastcall Wait(void* self, int, const void* action, bool flag) { CHECK(self == g_self && action == g_action && !flag); Log("wait"); return Step(); }
#pragma comment(linker, "/alternatename:?AIAction_PerformActionAndWait@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCreatureActionBase@@_N@Z=@Wait@16")
extern "C" long __fastcall Perform(void* self, int, const void* action) { CHECK(self == g_self && action == g_action); Log("perform"); return Step(); }
#pragma comment(linker, "/alternatename:?AIAction_PerformAction@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCreatureActionBase@@@Z=@Perform@12")
extern "C" void __fastcall ActionGone(void* self) { CHECK(self == g_action); Log("gone"); }
#pragma comment(linker, "/alternatename:??1CCreatureActionBase@@UAE@XZ=@ActionGone@4")
extern "C" { long ConstantFPS = 30; }
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_ConstantFPS")
static int g_loops; static int g_asked;                                // the clock: at first 1000, then later than the end for so many questions
extern "C" long __fastcall Now() { ++g_asked; return g_asked == 1 ? 1000 : g_asked - 2 < g_loops ? 941 : 940; }
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@Now@0")
static void Try(int loops, int failAt, int playAt, bool table, long bad)     // failAt: the step that does not come to its end; playAt: after this step the game at the table is on
{
    char expected[600] = "into wait gone "; bool result = true, on = playAt == 1; int i, step = 1;
    if (failAt == 1) result = false; else {
        for (i = 0; i < loops && result && !(table && on); ++i) { std::strcat(expected, "loop wait gone "); ++step; if (step == failAt) result = false; on = step >= playAt; }
        if (result && !(table && on)) { std::strcat(expected, "out perform gone "); if (++step == failAt) result = false; }
    }
    Group(); g_step = 0; g_failAt = failAt; g_playAt = playAt; g_bad_result = bad; g_game[0x20] = 0; At<void*>(g_self, 0x28) = g_other; Component(g_other, 0xCF, table ? g_game : 0);
    CHECK(Row(g_self, 0, &g_into, &g_loop, &g_out, (g_loops = loops, g_asked = 0, -2.0f)) == result); EXPECT(expected);
}
int main()
{
    int loops, failAt, playAt;
    for (loops = 0; loops < 5; ++loops) for (failAt = 0; failAt < 8; ++failAt) for (playAt = 1; playAt < 9; ++playAt) { Try(loops, failAt, playAt, true, 1 + 2 * (playAt & 1)); Try(loops, failAt, playAt, false, 4); }
    Try(0, 0, 9, true, 1); g_loops = 4; g_asked = 0; CHECK(Row(g_self, 0, &g_into, &g_loop, &g_out, 2.0f)); EXPECT("into wait gone out perform gone ");
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00948ef0_TEST PASS\n");
    return 0;
}
