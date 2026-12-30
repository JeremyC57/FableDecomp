// Behaviour test for 0x0064A060 CDrawStatUpdates::Update, linked with the row's object: the hero's three experiences and the points to spend (component 0x68, +0x14) are compared with those of the last time; after the
// first call every gain is shown with its kind and its amount, and the four numbers are kept.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }   // the other entries of the class tables

static int g_sink = 0, g_turn = 0;
static void Dirty() { char room[6000]; memset(room, ++g_turn % 3 ? 0xa5 : 0x5a, sizeof room); g_sink += room[g_sink & 7]; }      // the stack below holds a pattern, another one each time, so that a missing start value is seen
struct SComponent { long Type; void* Component; };
static char g_thing[0xc0];                                                                                  // type bits of the components +0x20, their map +0x44
static SComponent g_near[32][24]; static int g_nearAt; static char g_wrong[0x400];                           // the map gets neighbours of each entry that the thing has no bit for
static void Give(char* thing, long type, const SComponent* map, int count)
{
    thing[0x20 + type / 8] |= 1 << (type & 7); SComponent* out = g_near[g_nearAt++ & 31]; int n = 0;
    for (int i = 0; i < count; ++i) { if (!n || out[n - 1].Type < map[i].Type - 1) { out[n].Type = map[i].Type - 1; out[n++].Component = g_wrong; } if (n && out[n - 1].Type == map[i].Type) --n; out[n++] = map[i]; out[n].Type = map[i].Type + 1; out[n++].Component = g_wrong; }
    out[n].Type = 0x7fffffff; out[n].Component = g_wrong; Put(thing, 0x44, out); Put(thing, 0x48, out + n);
}
static char g_drawer[0x40], g_gui[0x300], g_bar[4], g_experience[0x20]; static long g_stats[3];
static char g_players[4], g_player[4]; static char* g_hero;
extern "C" const void* __fastcall MainPlayer(const void* players) { Word(players == g_players ? "" : "players?; "); return g_player; }
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@MainPlayer@4")
extern "C" const void* __fastcall Controlled(const void* player) { Word(player == g_player ? "" : "player?; "); return g_hero; }
#pragma comment(linker, "/alternatename:?PeekPControlledCreature@CPlayer@@QBEPBVCThingPlayerCreature@@XZ=@Controlled@4")
extern "C" long __fastcall StatOf(const void* experience, int, long stat) { Word(experience == g_experience && stat >= 0 && stat < 3 ? "" : "stat?; "); return g_stats[stat]; }
#pragma comment(linker, "/alternatename:?GetStatExperience@CTCHeroExperience@@QBEJW4EHeroExperienceStatCategory@@@Z=@StatOf@12")
extern "C" void __fastcall Show(void* bar, int, long kind, long change) { Word(bar == g_bar ? "show " : "show? "); Number(kind); Word(" "); Number(change); Word("; "); }
#pragma comment(linker, "/alternatename:?AddStatUpdate@CMultiStatBar@NPlayerGui@@QAEXW4EStatUpdateType@@J@Z=@Show@16")
extern "C" void __fastcall Update(void* drawer);
#pragma comment(linker, "/alternatename:@Update@4=?Update@CDrawStatUpdates@NPlayerGui@@QAEXXZ")

int main()
{
    static long previous[5] = { 10, 20, 30, 40, 0x5a5a5a5a }; static SComponent map[2] = { { 0x68, g_experience }, { 0x7fffffff, 0 } };
    memset(g_drawer, 0x5a, sizeof g_drawer); memset(g_gui, 0x5a, sizeof g_gui); Give(g_thing, 0x68, map, 1); Put(g_drawer, 4, (void*)g_gui); Put(g_drawer, 8, (void*)g_players); Put(g_drawer, 0x34, (void*)previous); g_drawer[0x30] = 0; Put(g_gui, 0x2f4, (void*)g_bar);
    static const struct { long Was[4], Is[4]; const char* Want; } cases[7] = {
        { { 10, 20, 30, 40 }, { 11, 22, 33, 44 }, "show 0 1; show 1 2; show 2 3; show 3 4; " }, { { 10, 20, 30, 40 }, { 10, 20, 30, 40 }, "" }, { { 10, 20, 30, 40 }, { 9, 25, 29, 41 }, "show 1 5; show 3 1; " },
        { { -1, -1, -1, -1 }, { 5, 6, 7, 8 }, "" }, { { 0, -1, 0, -1 }, { 5, 6, 7, 8 }, "show 0 5; show 2 7; " }, { { -1, 0, -1, 0 }, { 5, 6, 7, 8 }, "show 1 6; show 3 8; " }, { { -2, -2, -2, -2 }, { -1, 0, 1, 2 }, "show 0 1; show 1 2; show 2 3; show 3 4; " } };
    for (int first = 1; first >= 0; --first) for (int i = 0; i < 7; ++i) {
        memcpy(previous, cases[i].Was, 16); memcpy(g_stats, cases[i].Is, 12); Put(g_experience, 0x14, cases[i].Is[3]); g_drawer[0x30] = !first; g_hero = g_thing; g_words[0] = 0;
        Dirty(); Update(g_drawer); CHECK(strcmp(g_words, first ? "" : cases[i].Want) == 0 && memcmp(previous, cases[i].Is, 16) == 0 && previous[4] == 0x5a5a5a5a && g_drawer[0x30] == 1);
    }
    memcpy(previous, cases[0].Was, 16); g_drawer[0x30] = 0; g_thing[0x91] = 1; g_words[0] = 0; Dirty(); Update(g_drawer); g_hero = 0; Dirty(); Update(g_drawer);
    CHECK(!g_words[0] && memcmp(previous, cases[0].Was, 16) == 0 && !g_drawer[0x30]);
    puts("0064a060_TEST PASS");
    return 0;
}
