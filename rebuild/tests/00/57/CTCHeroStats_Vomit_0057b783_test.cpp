// Behaviour test for 0x0057B783: CTCHeroStats::Vomit()
// linked with the row's own object: the time of the loop, the animation, the count, the score, the deed and what is kept in the stats.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct SEntry { long Type; void* Component; };
struct SThing { char Head[0x20]; unsigned long Present[9]; SEntry* First; SEntry* Last; SEntry* Capacity; long Compare; };                      // bits +0x20, map +0x44
struct SDefs { char Head[0xDC]; char* Stats; };
static char g_stats[0x1C0], g_statsDef[0xC0], g_manager, g_player, g_board[4], g_deeds[4]; static SDefs g_defs; static SThing g_parent, g_hero; static SThing* g_controlled; static unsigned long g_seed, g_random; static long g_range; static bool g_free; static float g_pos[3]; static float g_loop; static void* g_action;
extern "C" { long g_fps; }
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_g_fps")
static int g_strings;
extern "C" void* __fastcall PeekManager(void* self) { CHECK(self == g_stats); return &g_manager; }
extern "C" void* __fastcall MainPlayer(void* self) { CHECK(self == &g_manager); return &g_player; }
extern "C" void* __fastcall Controlled(void* self) { CHECK(self == &g_player); return g_controlled; }
extern "C" void* __fastcall Definitions(void* self) { CHECK(self == g_stats); return &g_defs; }
extern "C" void* __fastcall WorldSeed(void* self) { CHECK(self == g_stats); return &g_seed; }
extern "C" unsigned long __fastcall Random(unsigned long range, unsigned long* seed) { CHECK(seed == &g_seed); g_range = range; return g_random; }
extern "C" const char** __fastcall NameCtor(const char** self, int, const char* text, long length) { ++g_strings; CHECK(length == -1); *self = text; return self; }
extern "C" void __fastcall NameDtor(const char** self) { --g_strings; CHECK(*self != 0); *self = 0; }
extern "C" void* __fastcall MakeAction(char* self, int, void* creature, const char** into, const char** loop, const char** out, float time, unsigned long b, long c, long d)
{
    CHECK(creature == g_controlled && !strcmp(*into, "ST_PUKE_INTO") && !strcmp(*loop, "ST_PUKE_LOOP") && !strcmp(*out, "ST_PUKE_OUTOF") && (unsigned char)b == 0 && c == 0 && d == 1 && g_strings == 3);
    At<const char*>(self, 0xBC) = *loop; At<const char*>(self, 0xC0) = *out; g_strings += 2; g_loop = time; g_action = self; Log("action"); return self;
}
extern "C" void __fastcall ActionBaseDtor(void* self) { CHECK(self == g_action && g_strings == 0); Log("end"); }
extern "C" unsigned long __fastcall TestBit(unsigned long* bits, int, unsigned int type) { CHECK(bits == g_parent.Present && type == 0x10D || bits == g_hero.Present && type == 0x51); return (bits[type / 32] >> (type & 31) & 1) | 0xFFFFFF00; }
extern "C" void __fastcall Score(char* self, int, long activity, float score, unsigned long better) { char line[64]; CHECK(activity == 15 && (unsigned char)better == 0); sprintf(line, "score%d:%g", self - g_board, score); Log(line); }
extern "C" unsigned long __fastcall IsFree(void* self, int, void* action) { CHECK(self == g_controlled && action == g_action); Log("free?"); return g_free ? 0xFFFFFF01 : 0xFFFFFF00; }
extern "C" unsigned long __fastcall SetAction(void* self, int, void* action) { CHECK(self == &g_hero && action == g_action); Log("start"); return 1; }
extern "C" void* __fastcall GetPos(void* self) { CHECK(self == &g_hero); return g_pos; }
extern "C" long __fastcall PostDeed(char* self, int, long type, void* pos, void* thing, void* creature, long post, unsigned long b1, unsigned long b2, void* faction, unsigned long b3, long l1) { CHECK(type == 0x15 && pos == g_pos && !thing && !creature && post == 7 && !(unsigned char)b1 && (unsigned char)b2 == 1 && !faction && !(unsigned char)b3 && !l1); char line[16]; sprintf(line, "deed%d", self - g_deeds); Log(line); return 4711; }
extern "C" long __fastcall Frame() { return 5000; }
#pragma comment(linker, "/alternatename:?PeekPlayerManager@CTCBase@@IBEABVCPlayerManager@@XZ=@PeekManager@4")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QBEABVCPlayer@@XZ=@MainPlayer@4")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@Controlled@4")
#pragma comment(linker, "/alternatename:?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ=@Definitions@4")
#pragma comment(linker, "/alternatename:?GetPWorldSeed@CTCBase@@IBEPAKXZ=@WorldSeed@4")
#pragma comment(linker, "/alternatename:?GFRandom@@YIKKPAK@Z=@Random@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@NameCtor@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@NameDtor@4")
#pragma comment(linker, "/alternatename:??0CCreatureAction_PlayIntoLoopOutOfAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@11M_NJJ@Z=@MakeAction@40")
#pragma comment(linker, "/alternatename:??1CCreatureActionBase@@UAE@XZ=@ActionBaseDtor@4")
#pragma comment(linker, "/alternatename:?test@?$bitset@$0BBC@@std@@QBE_NI@Z=@TestBit@12")
#pragma comment(linker, "/alternatename:?UpdateScoreForActivity@CTCHeroOnlineScoreboard@@QAEXW4EOnlineScoreboardActivity@1@M_N@Z=@Score@20")
#pragma comment(linker, "/alternatename:?IsFreeToPerformAction@CThingCreatureBase@@QBE_NABVCCreatureActionBase@@@Z=@IsFree@12")
#pragma comment(linker, "/alternatename:?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z=@SetAction@12")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@GetPos@4")
#pragma comment(linker, "/alternatename:?PostDeed@CTCHeroOpinionDeedLog@@QAEJW4EOpinionDeedType@@ABVC3DVector@@PBVCThing@@PAVCThingAICreature@@W4EOpinionPostDeedType@@_N5PBVCFaction@@5J@Z=@PostDeed@48")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@Frame@0")
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?Vomit@CTCHeroStats@@QAEXXZ")
static long& Stat(int offset) { return At<long>(g_stats, offset); }
// one call: the drunkenness, what the random generator gives; the range it is asked for and the loop time that has to come out
static void Run(float drunk, unsigned long random, long range, float time, const char* log)
{
    memset(g_stats, 0, sizeof(g_stats)); At<void*>(g_stats, 4) = &g_parent; Stat(0xEC) = 6; At<float>(g_stats, 0x19C) = drunk; At<float>(g_stats, 0x1A0) = 1.5f; Stat(0x1AC) = 77; Stat(0x1B0) = 78; Stat(0x1B4) = 79; At<float>(g_stats, 0x1A4) = 2; At<float>(g_stats, 0x1A8) = 3;
    g_random = random; g_strings = 0; Function(g_stats); EXPECT(log);
    CHECK(g_range == range && g_loop == time && g_strings == 0);
    CHECK(Stat(0xEC) == 7 && At<float>(g_stats, 0x19C) == drunk && At<float>(g_stats, 0x1A4) == 2 && At<float>(g_stats, 0x1A8) == 3);
    bool started = g_free; CHECK(Stat(0x1AC) == (started ? -1 : 77) && Stat(0x1B0) == (strstr(log, "deed") ? 4711 : 78) && Stat(0x1B4) == (started ? 5000 + (long)(g_fps * time) : 79) && At<float>(g_stats, 0x1A0) == (started ? 0.0f : 1.5f));
}
int main()
{
    g_defs.Stats = g_statsDef; At<long>(g_statsDef, 0x8C) = 2; At<long>(g_statsDef, 0x90) = 10; At<float>(g_statsDef, 0x9C) = 0.5f; g_fps = 30; g_controlled = &g_hero;
    SEntry p[4] = { { 0x10C, g_board + 1 }, { 0x10D, g_board }, { 0x10E, g_board + 2 }, { 0x7FFF, g_board + 3 } }; g_parent.First = p; g_parent.Last = g_parent.Capacity = p + 3; g_parent.Present[0x10D / 32] = 1 << (0x10D & 31);
    SEntry h[4] = { { 0x50, g_deeds + 1 }, { 0x51, g_deeds }, { 0x52, g_deeds + 2 }, { 0x7FFF, g_deeds + 3 } }; g_hero.First = h; g_hero.Last = g_hero.Capacity = h + 3; g_hero.Present[0x51 / 32] = 1 << (0x51 & 31);
    g_free = true;
    Run(6, 3, 5, 5, "action score0:7 free? deed0 start end ");                 // (6 - 3) / 0.5 = 6 seconds: a random number below 6 + 1 - 2, and the smallest time
    Run(5.25f, 0, 3, 2, "action score0:7 free? deed0 start end ");             // 4.5 seconds: 3.5 is cut to 3
    Run(8, 1, 9, 3, "action score0:7 free? deed0 start end ");                 // 10 seconds: just the greatest time
    Run(50, 8, 9, 10, "action score0:7 free? deed0 start end ");               // more than the greatest time counts as that
    g_hero.Present[2] = 0; Run(6, 1, 5, 3, "action score0:7 free? start end ");                                                                 // no deed log
    g_hero.Present[2] = 1 << (0x51 & 31); g_hero.Last = h + 1; Run(6, 1, 5, 3, "action score0:7 free? deed0 start end "); h[1].Component = g_deeds + 1; Run(6, 1, 5, 3, "action score0:7 free? deed1 start end "); h[1].Component = g_deeds;   // the bit without an entry: what stands at the end
    g_hero.Last = h + 3; h[1].Type = 0x50; Run(6, 1, 5, 3, "action score0:7 free? deed3 start end "); h[1].Type = 0x51;
    p[1].Type = 0x10C; Run(6, 1, 5, 3, "action score3:7 free? deed0 start end "); g_parent.Last = p + 1; p[1].Type = 0x10D; Run(6, 1, 5, 3, "action score0:7 free? deed0 start end "); g_parent.Last = p + 3;
    g_free = false; Run(6, 1, 5, 3, "action score0:7 free? end ");             // busy: counted and scored, but nothing starts
    Run(6, 0x7FFFFFFF, 5, 2147483649.0f, "action score0:7 free? end ");        // the sum is a number without a sign
    g_free = true; g_controlled = 0; Run(6, 1, 5, 3, "action score0:7 free? end ");                                                               // no creature: the times are kept all the same
    printf(g_fails ? "0057b783_TEST FAIL\n" : "0057b783_TEST PASS\n");
    return g_fails ? 1 : 0;
}
