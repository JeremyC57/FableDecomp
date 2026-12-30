// Behaviour test for 0x00490927 CSubtitleRenderer::IsAllowedToSetText, linked with the row's object: every condition by itself. The game has drawn a frame, the screen is not faded out (or the call forces it),
// no region is loading, the hero screens are closed, the hero lives, and neither the quest completion screen (component 0xfc, open flag +0x0d) nor the menu (0xc6, +0x0c) is open.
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
extern "C" { void* g_guiPointer[2]; }
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_g_guiPointer")
extern "C" { char* g_game; }
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_game")
static char g_gameBody[0x16200], g_display[0x100], g_world[8], g_gui[8], g_screens[0x40], g_player[4]; static bool g_loading; static char* g_hero;
extern "C" bool __fastcall IsLoading(const void* world) { Word(world == g_world ? "" : "world?; "); return g_loading; }
#pragma comment(linker, "/alternatename:?IsPerformingRegionLoad@CWorld@@QBE_NXZ=@IsLoading@4")
extern "C" void* __fastcall Screens(const void* gui) { Word(gui == g_gui ? "" : "gui?; "); return g_screens; }
#pragma comment(linker, "/alternatename:?GetPHeroInfoScreensManager@CPlayerGui@@QBEPAVCManager@NHeroInformationScreens@@XZ=@Screens@4")
extern "C" const void* __fastcall MyPlayer(const void* world) { Word(world == g_world ? "" : "world?; "); return g_player; }
#pragma comment(linker, "/alternatename:?PeekMyPlayer@CWorld@@QBEPBVCPlayer@@XZ=@MyPlayer@4")
extern "C" const void* __fastcall Controlled(const void* player) { Word(player == g_player ? "" : "player?; "); return g_hero; }
#pragma comment(linker, "/alternatename:?PeekPControlledCreature@CPlayer@@QBEPBVCThingPlayerCreature@@XZ=@Controlled@4")
extern "C" bool __fastcall Allowed(const void* renderer, int, bool force);
#pragma comment(linker, "/alternatename:@Allowed@12=?IsAllowedToSetText@CSubtitleRenderer@@QBE_N_N@Z")

int main()
{
    enum { NOT_DRAWN = 1, FADED = 2, LOADING = 4, SCREENS = 8, NO_HERO = 16, DEAD = 32, QUEST = 64, QUEST_OPEN = 128, MENU = 256, MENU_OPEN = 512, FORCE = 1024, NULLS = 2048 };
    static char quest[0x20], menu[0x20]; static SComponent map[3];
    for (int c = 0; c < 4096; ++c) {
        memset(g_gameBody, 0x5a, sizeof g_gameBody); memset(g_display, 0x5a, sizeof g_display); memset(g_screens, 0x5a, sizeof g_screens); memset(g_thing, 0, sizeof g_thing); memset(quest, 0x5a, sizeof quest); memset(menu, 0x5a, sizeof menu);
        g_game = g_gameBody; Put(g_game, 0x28, (void*)g_display); Put(g_game, 0x24, (void*)g_world); g_game[0x161e2] = (c & NOT_DRAWN) == 0; g_display[0xbc] = (c & FADED) != 0; g_loading = (c & LOADING) != 0;
        g_guiPointer[0] = g_gui; g_screens[0x34] = (c & SCREENS) != 0; g_hero = c & NO_HERO ? 0 : g_thing; g_thing[0x91] = c & DEAD ? 0x5b : 0x5a;
        quest[0xd] = (c & QUEST_OPEN) != 0; menu[0xc] = (c & MENU_OPEN) != 0; int n = 0;
        if (c & MENU) { map[n].Type = 0xc6; map[n++].Component = c & NULLS ? 0 : menu; } if (c & QUEST) { map[n].Type = 0xfc; map[n++].Component = c & NULLS ? 0 : quest; }
        map[n].Type = 0x7fffffff; map[n].Component = 0; if (c & MENU) Give(g_thing, 0xc6, map, n); if (c & QUEST) Give(g_thing, 0xfc, map, n);
        bool open = !(c & NULLS) && ((c & (QUEST | QUEST_OPEN)) == (QUEST | QUEST_OPEN) || (c & (MENU | MENU_OPEN)) == (MENU | MENU_OPEN));
        bool want = !(c & (NOT_DRAWN | LOADING | SCREENS | NO_HERO | DEAD)) && (!(c & FADED) || (c & FORCE)) && !open;
        g_words[0] = 0; Dirty(); CHECK(Allowed(g_gui + 4, 0, (c & FORCE) != 0) == want && !g_words[0]);
    }
    puts("00490927_TEST PASS");
    return 0;
}
