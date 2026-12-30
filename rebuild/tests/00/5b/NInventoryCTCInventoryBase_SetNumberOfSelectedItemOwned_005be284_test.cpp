// Behaviour test for 0x005BE284 CTCInventoryBase::SetNumberOfSelectedItemOwned, linked with the row's object: for an item the most allowed (+0x30) comes from the category that is chosen, or is 1, and the number
// owned (+0x2c) is the sum over the hero's three inventories (components 0x11, 0x13, 0x12) that are there; without an item, or without a living hero, none is owned.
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
static char g_owner[0x40], g_category[4], g_bags[3][4]; static bool g_chosen;
static char g_players[4], g_player[4]; static char* g_hero;
extern "C" const void* __fastcall MainPlayer(const void* players) { Word(players == g_players ? "" : "players?; "); return g_player; }
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QBEABVCPlayer@@XZ=@MainPlayer@4")
extern "C" const void* __fastcall Controlled(const void* player) { Word(player == g_player ? "" : "player?; "); return g_hero; }
#pragma comment(linker, "/alternatename:?PeekPControlledCreature@CPlayer@@QBEPBVCThingPlayerCreature@@XZ=@Controlled@4")
extern "C" const void* __fastcall Players(const void* component) { Word(component == g_owner ? "" : "component?; "); return g_players; }
#pragma comment(linker, "/alternatename:?PeekPlayerManager@CTCBase@@IBEABVCPlayerManager@@XZ=@Players@4")
extern "C" void* __fastcall Selected(void* self) { Word(self == g_owner ? "category; " : "category?; "); return g_chosen ? g_category : 0; }
#pragma comment(linker, "/alternatename:?GetSelectedCategory@CTCInventoryBase@NInventory@@QAEPAVCCategory@2@XZ=@Selected@4")
extern "C" long __fastcall MostAllowed(const void* category) { Word(category == g_category ? "most; " : "most?; "); return 25; }
#pragma comment(linker, "/alternatename:?GetHighlightedItemMaxInCategory@CCategory@NInventory@@QBEJXZ=@MostAllowed@4")
extern "C" long __fastcall NumberOf(const void* bag, int, long item) { Word("bag "); Number(((char*)bag - g_bags[0]) / 4); Word(item == 321 ? "; " : "?; "); return bag == g_bags[0] ? 3 : bag == g_bags[1] ? 50 : 700; }
#pragma comment(linker, "/alternatename:?GetNumberOfItemsOfTypeInInventory@CTCInventoryBase@NInventory@@QBEJJ@Z=@NumberOf@12")
extern "C" void __fastcall SetNumber(void* self, int, long item);
#pragma comment(linker, "/alternatename:@SetNumber@12=?SetNumberOfSelectedItemOwned@CTCInventoryBase@NInventory@@IAEXJ@Z")

int main()
{
    static SComponent map[4]; static const long none[3] = { 0, -1, -70 };
    for (int c = 0; c < 64; ++c) {
        memset(g_owner, 0x5a, sizeof g_owner); memset(g_thing, 0, sizeof g_thing); g_chosen = (c & 8) != 0; g_hero = c & 16 ? 0 : g_thing; g_thing[0x91] = c & 32 ? 1 : 2; g_words[0] = 0;
        int n = 0, k; for (k = 0; k < 3; ++k) if (c >> k & 1) { map[n].Type = 0x11 + k; map[n++].Component = g_bags[k]; }           // bag 0 = 0x11, 1 = 0x12, 2 = 0x13
        map[n].Type = 0x7fffffff; map[n].Component = 0; for (k = 0; k < 3; ++k) if (c >> k & 1) Give(g_thing, 0x11 + k, map, n);
        bool lives = !(c & 48); char want[200]; sprintf(want, "category; %s%s%s%s", c & 8 ? "most; " : "", lives && c & 1 ? "bag 0; " : "", lives && c & 4 ? "bag 2; " : "", lives && c & 2 ? "bag 1; " : "");
        Dirty(); SetNumber(g_owner, 0, 321); CHECK(strcmp(g_words, want) == 0 && AT(long, g_owner, 0x30) == (c & 8 ? 25 : 1));
        CHECK(AT(long, g_owner, 0x2c) == (lives ? (c & 1 ? 3 : 0) + (c & 2 ? 50 : 0) + (c & 4 ? 700 : 0) : 0) && AT(long, g_owner, 0x28) == 0x5a5a5a5a && AT(long, g_owner, 0x34) == 0x5a5a5a5a);
    }
    for (int i = 0; i < 3; ++i) { memset(g_owner, 0x5a, sizeof g_owner); g_words[0] = 0; Dirty(); SetNumber(g_owner, 0, none[i]); CHECK(!g_words[0] && AT(long, g_owner, 0x30) == 1 && AT(long, g_owner, 0x2c) == 0); }
    puts("005BE284_TEST PASS");
    return 0;
}
