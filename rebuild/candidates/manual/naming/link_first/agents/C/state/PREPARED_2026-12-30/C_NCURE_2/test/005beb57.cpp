// Behaviour test for 0x005BEB57 CTCInventoryBase::GetMiniMapGraphic, linked with the row's object: the graphic of the region's map name (+0x28) out of the map of the gui definition (+0x94c), 0 for an unknown one; for the
// prison courtyard, with a living hero above the edge height, the graphic of the upper courtyard. Every name that is made is destroyed.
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
extern "C" { float g_edge = 12.5f; }
#pragma comment(linker, "/alternatename:?g_mapEdgeZ@@3MB=_g_edge")
static char g_owner[4], g_def[0x960], g_region[0x40]; static float g_place[3]; static int g_alive;
static char g_players[4], g_player[4]; static char* g_hero;
extern "C" const void* __fastcall MainPlayer(const void* players) { Word(players == g_players ? "" : "players?; "); return g_player; }
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QBEABVCPlayer@@XZ=@MainPlayer@4")
extern "C" const void* __fastcall Controlled(const void* player) { Word(player == g_player ? "" : "player?; "); return g_hero; }
#pragma comment(linker, "/alternatename:?PeekPControlledCreature@CPlayer@@QBEPBVCThingPlayerCreature@@XZ=@Controlled@4")
extern "C" const void* __fastcall Players(const void* component) { Word(component == g_owner ? "" : "component?; "); return g_players; }
#pragma comment(linker, "/alternatename:?PeekPlayerManager@CTCBase@@IBEABVCPlayerManager@@XZ=@Players@4")
extern "C" const void* __fastcall GuiDef() { return g_def; }
#pragma comment(linker, "/alternatename:?PeekGuiDef@CPlayerGui@@SIABVCPlayerGuiDef@@XZ=@GuiDef@0")
extern "C" const void* __fastcall Place(const void* thing) { Word(thing == g_thing ? "" : "place?; "); return g_place; }
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@Place@4")
extern "C" void* __fastcall MakeText(const char** self, int, const char* text, long n) { if (n != -1) Word("text?; "); *self = text; ++g_alive; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
extern "C" void __fastcall DropText(const char** self) { *self = "gone"; --g_alive; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@4")
static struct SNode { long Links[4]; const char* Name; long Graphic; } g_nodes[4]; static int g_held;                 // the nodes of the map; node 3 is the end
static void* FindNode(const void* map, const char* name) { Word(map == g_def + 0x94c ? "find " : "find? "); Word(name); Word("; "); for (int i = 0; i < g_held; ++i) if (!strcmp(g_nodes[i].Name, name)) return g_nodes + i; return g_nodes + 3; }
class CCharString { public: const char* Text; };
namespace std {
template <class A, class B> struct pair { A first; B second; }; template <class T> struct _Rb_tree_node; template <class T> struct _Select1st; template <class T> struct less; template <class T> class allocator;
template <class K, class V, class S, class C, class A> class _Rb_tree { template <class K2> _Rb_tree_node<V>* _M_find(const K2&) const; };
typedef pair<const CCharString, long> TEntry; typedef _Rb_tree<CCharString, TEntry, _Select1st<TEntry>, less<CCharString>, allocator<TEntry> > TTree;
template <> template <> _Rb_tree_node<TEntry>* TTree::_M_find<CCharString>(const CCharString& name) const { return (_Rb_tree_node<TEntry>*)FindNode(this, name.Text); }
}
extern "C" unsigned long __fastcall Graphic(const void* self, int, void* region);
#pragma comment(linker, "/alternatename:@Graphic@12=?GetMiniMapGraphic@CTCInventoryBase@NInventory@@QBEKAAVCRegion@@@Z")

int main()
{
    static const char* const names[3] = { "MINIMAP_PRISONCOURTYARD1", "MINIMAP_PRISONCOURTYARD2", "MINIMAP_OAKVALE" }; Put(g_def, 0x94c, (void*)(g_nodes + 3)); g_held = 3;
    for (int n = 0; n < 3; ++n) { g_nodes[n].Name = names[n]; g_nodes[n].Graphic = 501 + n; }
    static const struct { const char* Name; int Hero; float Z; unsigned long Want; } cases[9] = { { "MINIMAP_OAKVALE", 0, 20.0f, 503 }, { "MINIMAP_NOWHERE", 0, 20.0f, 0 }, { "MINIMAP_PRISONCOURTYARD1", 0, 20.0f, 502 }, { "MINIMAP_PRISONCOURTYARD1", 0, 12.5f, 501 },
        { "MINIMAP_PRISONCOURTYARD1", 0, 12.6f, 502 }, { "MINIMAP_PRISONCOURTYARD1", 1, 20.0f, 501 }, { "MINIMAP_PRISONCOURTYARD1", 2, 20.0f, 501 }, { "MINIMAP_PRISONCOURTYARD2", 0, 20.0f, 502 }, { "MINIMAP_PRISONCOURTYARD1", 0, 3.0f, 501 } };
    for (int i = 0; i < 9; ++i) {
        Put(g_region, 0x28, cases[i].Name); g_hero = cases[i].Hero == 1 ? 0 : g_thing; g_thing[0x91] = cases[i].Hero == 2; g_place[0] = g_place[1] = 5.0f; g_place[2] = cases[i].Z; g_words[0] = 0; g_alive = 0;
        char want[300]; sprintf(want, "find %s; %s%s", cases[i].Name, i == 1 ? "" : "find MINIMAP_PRISONCOURTYARD1; ", i == 2 || i == 4 ? "find MINIMAP_PRISONCOURTYARD2; " : "");
        Dirty(); CHECK(Graphic(g_owner, 0, g_region) == cases[i].Want && strcmp(g_words, want) == 0 && g_alive == 0);
    }
    puts("005beb57_TEST PASS");
    return 0;
}
