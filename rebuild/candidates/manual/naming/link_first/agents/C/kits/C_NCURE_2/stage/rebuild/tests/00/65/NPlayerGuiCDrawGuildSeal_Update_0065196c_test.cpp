// Behaviour test for 0x0065196C CDrawGuildSeal::Update, linked with the row's object: the seal shows whether the hero can go up a level (kept at +0x29); when that becomes true, an empty message with the graphic of the
// definition (+0x1bc) is added. After the end of the message on show (+0x60) the next one is taken when no cutscene and no film runs and one is waiting (+0x68, +0x78).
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
static char g_seal[0x90], g_gui[0x100], g_component[0x30], g_world[0x100], g_script[4], g_experience[4], g_def[0x1c0]; static bool g_child, g_ready, g_film; static long g_frame; static void* g_text;
static char g_players[4], g_player[4]; static char* g_hero;
extern "C" const void* __fastcall MainPlayer(const void* players) { Word(players == g_players ? "" : "players?; "); return g_player; }
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@MainPlayer@4")
extern "C" const void* __fastcall Controlled(const void* player) { Word(player == g_player ? "" : "player?; "); return g_hero; }
#pragma comment(linker, "/alternatename:?PeekPControlledCreature@CPlayer@@QBEPBVCThingPlayerCreature@@XZ=@Controlled@4")
extern "C" bool __fastcall IsChild(const void* hero) { Word(hero == g_thing ? "" : "child?; "); return g_child; }
#pragma comment(linker, "/alternatename:?IsChild@CThingCreatureBase@@QBE_NXZ=@IsChild@4")
extern "C" bool __fastcall IsReady(const void* experience) { Word(experience == g_experience ? "" : "ready?; "); return g_ready; }
#pragma comment(linker, "/alternatename:?IsReadyToLevelUp@CTCHeroExperience@@QBE_NXZ=@IsReady@4")
extern "C" const void* __fastcall GuiDef() { return g_def; }
#pragma comment(linker, "/alternatename:?PeekGuiDef@CPlayerGui@@SIABVCPlayerGuiDef@@XZ=@GuiDef@0")
extern "C" void* __fastcall MakeText(void* self, int, const char* text, long n) { Word(!*text && n == -1 ? "text; " : "text?; "); g_text = self; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
extern "C" void __fastcall DropText(void* self) { Word(self == g_text ? "drop; " : "drop?; "); }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@4")
extern "C" void __fastcall AddMessage(void* seal, int, const void* text, long graphic, bool flag) { Word(seal == g_seal && text == g_text && g_seal[0x29] == 1 && !flag ? "message " : "message? "); Number(graphic); Word("; "); }
#pragma comment(linker, "/alternatename:?AddMessage@CDrawGuildSeal@NPlayerGui@@QAEXABVCCharString@@J_N@Z=@AddMessage@20")
extern "C" long __fastcall Frame() { return g_frame; }
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@Frame@0")
extern "C" void __fastcall NextMessage(void* seal) { Word(seal == g_seal ? "next; " : "next?; "); }
#pragma comment(linker, "/alternatename:?DisplayNextMessage@CDrawGuildSeal@NPlayerGui@@QAEXXZ=@NextMessage@4")
static bool __fastcall InFilm(const void* script) { Word(script == g_script ? "" : "script?; "); return g_film; }
extern "C" void __fastcall Update(void* seal);
#pragma comment(linker, "/alternatename:@Update@4=?Update@CDrawGuildSeal@NPlayerGui@@QAEXXZ")

int main()
{
    enum { NO_SPENDING = 1, NO_TELEPORT = 2, NO_HERO = 4, DEAD = 8, CHILD = 16, NO_COMPONENT = 32, NULL_COMPONENT = 64, READY = 128, WAS_READY = 256 };
    static void* table[0x18c]; for (int t = 0; t < 0x18c; ++t) table[t] = (void*)UnusedSlot;
    table[0x62c / 4] = (void*)InFilm; Put(g_script, 0, (void*)table); static SComponent map[2] = { { 0x68, g_experience }, { 0x7fffffff, 0 } };
    memset(g_seal, 0x5a, sizeof g_seal); memset(g_gui, 0x5a, sizeof g_gui); memset(g_component, 0x5a, sizeof g_component); memset(g_world, 0x5a, sizeof g_world);
    Put(g_seal, 4, (void*)g_gui); Put(g_seal, 8, (void*)g_players); Put(g_seal, 0xc, (void*)g_world); Put(g_seal, 0x10, (void*)g_component); Put(g_component, 0x24, (void*)g_world); Put(g_world, 0x38, (void*)g_script); Put(g_def, 0x1bc, 4711L);
    Put(g_seal, 0x68, 100L); Put(g_seal, 0x78, 100L); Put(g_seal, 0x60, 50L); g_gui[0xf6] = 0; g_frame = 51;
    for (int c = 0; c < 512; ++c) {
        g_world[0xd6] = !(c & NO_SPENDING); g_world[0xd5] = !(c & NO_TELEPORT); g_hero = c & NO_HERO ? 0 : g_thing; memset(g_thing, 0, sizeof g_thing); g_thing[0x91] = (c & DEAD) != 0; g_child = (c & CHILD) != 0;
        map[0].Component = c & NULL_COMPONENT ? 0 : g_experience; if (!(c & NO_COMPONENT)) Give(g_thing, 0x68, map, 1); g_ready = (c & READY) != 0; g_seal[0x29] = (c & WAS_READY) != 0;
        bool can = !(c & 127); g_words[0] = 0; Dirty(); Update(g_seal);
        CHECK(g_seal[0x29] == (can && g_ready) && strcmp(g_words, can && g_ready && !(c & WAS_READY) ? "text; message 4711; drop; " : "") == 0);
    }
    for (int m = 0; m < 32; ++m) {
        g_frame = m & 1 ? 50 : 51; if (m & 2) g_frame = 7; g_gui[0xf6] = (m & 4) != 0; g_film = (m & 8) != 0; Put(g_seal, 0x78, m & 16 ? 100L : 104L); g_words[0] = 0; Dirty(); Update(g_seal); CHECK(strcmp(g_words, m ? "" : "next; ") == 0);
    }
    CHECK(AT(long, g_seal, 0x60) == 50 && AT(long, g_seal, 0x68) == 100 && g_seal[0x28] == 0x5a && g_seal[0x2a] == 0x5a);
    puts("0065196c_TEST PASS");
    return 0;
}
