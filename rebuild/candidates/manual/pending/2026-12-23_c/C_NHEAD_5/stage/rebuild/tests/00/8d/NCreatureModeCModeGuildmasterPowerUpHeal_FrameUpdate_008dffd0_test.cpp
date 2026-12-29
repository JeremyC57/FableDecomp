// Links the row's object: NCreatureMode::CModeGuildmasterPowerUpHeal::FrameUpdate. When its time (+0x74) is over or no helper of the boss lives the followers are released.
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
#pragma comment(linker, "/alternatename:@Row@4=?FrameUpdate@CModeGuildmasterPowerUpHeal@NCreatureMode@@UAEXXZ")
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
static const void* g_action;
extern "C" void* __fastcall MakeAction(void* self, int, void* creature) { CHECK(creature == g_thing); Log("action"); g_action = self; return self; }
#pragma comment(linker, "/alternatename:??0CCombatAction_Guildmaster_HealFollowersRelease@@QAE@AAVCThingCreatureBase@@@Z=@MakeAction@12")
extern "C" bool __fastcall SetAction(void* self, int, const void* action) { CHECK(self == g_thing && action == g_action); Log("set"); return true; }
#pragma comment(linker, "/alternatename:?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z=@SetAction@12")
extern "C" void __fastcall ActionGone(void* self) { CHECK(self == g_action); Log("gone"); }
#pragma comment(linker, "/alternatename:??1CCombatActionBase@@UAE@XZ=@ActionGone@4")
static long g_helpers; static char g_boss[4];
extern "C" long __fastcall Helpers(void* self) { CHECK(self == g_boss); Log("helpers"); return g_helpers; }
#pragma comment(linker, "/alternatename:?CountLivingHelpers@CTCBoss@@QAEJXZ=@Helpers@4")
int main()
{
    Clear(); At<void*>(g_self, 4) = g_thing; Component(g_thing, 0xAD, g_boss); At<long>(g_self, 0x74) = 4; g_helpers = 2;
    Row(g_self); EXPECT("frame helpers "); CHECK(At<long>(g_self, 0x74) == 3); g_helpers = 0; Row(g_self); EXPECT("frame helpers action set gone "); CHECK(At<long>(g_self, 0x74) == 2);
    g_helpers = 1; Row(g_self); EXPECT("frame helpers "); Row(g_self); EXPECT("frame action set gone "); CHECK(At<long>(g_self, 0x74) == 0); Row(g_self); EXPECT("frame action set gone ");
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("008dffd0_TEST PASS\n");
    return 0;
}
