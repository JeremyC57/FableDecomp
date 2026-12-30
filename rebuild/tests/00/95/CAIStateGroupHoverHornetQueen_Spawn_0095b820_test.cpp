// Behaviour test for 0x0095B820 CAIStateGroup_HoverHornetQueen::Spawn with the search it uses, linked with the row's object: the queen shoots her babies; every living hornet of the picnic within 60 becomes a helper of the
// boss (component 0xad) and stays in the level when the queen does (+0x92 bit 4). The state ends when it cannot go on, before or after.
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
static bool g_testing = false; static char g_heap[1 << 19]; static unsigned int g_heapAt = 0; static int g_blocks = 0;            // memory without reuse: each block is given back once, and what is given back is spoiled
extern "C" void* __cdecl malloc(unsigned int n) { char* p = g_heap + g_heapAt + 16; g_heapAt += (n + 31) & ~15; if (g_heapAt > sizeof g_heap) exit(4); Put(p, -4, (long)n + 1); if (g_testing) { memset(p, 0x5a, n); ++g_blocks; } return p; }
extern "C" void __cdecl free(void* block) { char* p = (char*)block; if (!p || !g_testing) return; if (p < g_heap || p >= g_heap + g_heapAt || !AT(long, p, -4)) { Word("free?; "); return; } memset(p, 0x5b, AT(long, p, -4) - 1); Put(p, -4, 0L); --g_blocks; }
extern "C" { unsigned long NoLookups, NoThingsScanned, SearchID; long MaxLayers; long LayerInfo[2][4]; }
#pragma comment(linker, "/alternatename:?NoLookups@CThingSearchTools@@2KA=_NoLookups")
#pragma comment(linker, "/alternatename:?NoThingsScanned@CThingSearchTools@@2KA=_NoThingsScanned")
#pragma comment(linker, "/alternatename:?SearchID@CThingSearchTools@@2KA=_SearchID")
#pragma comment(linker, "/alternatename:?MaxLayers@NThingMap@@3JA=_MaxLayers")
#pragma comment(linker, "/alternatename:?LayerInfo@NThingMap@@3QBVCLayerInfo@1@B=_LayerInfo")
// the rough map: two maps of 16 by 16 beside each other from (100, 100), each with a layer of cells of 2 and one of cells of 8; a node holds an entry (+4 its thing, +0x4c the last search that saw it)
struct SNode { char* Entry; SNode* Next; };
static SNode* g_cells[2][2][64]; static SNode** g_layers[2][2][3]; static long g_sizes[2][2][5]; static char g_maps[2][0x34], g_tools[0x40]; static void* g_mapList[2]; static SNode g_nodes[64]; static int g_nodeCount;
static char g_things[8][0xc0], g_entries[8][0x60]; static long g_area[4];
static void NewMaps()
{
    memset(g_cells, 0, sizeof g_cells); memset(g_things, 0x5a, sizeof g_things); memset(g_entries, 0, sizeof g_entries); memset(g_tools, 0x5a, sizeof g_tools); g_nodeCount = 0; MaxLayers = 2; LayerInfo[0][1] = 1; LayerInfo[1][1] = 3; g_mapList[0] = g_maps[0]; g_mapList[1] = g_maps[1];
    for (int m = 0; m < 2; ++m) { memset(g_maps[m], 0x5a, 0x34); Put(g_maps[m], 4, (void*)g_sizes[m]); Put(g_maps[m], 0x14, (void*)g_layers[m]); for (int l = 0; l < 2; ++l) { g_sizes[m][l][1] = l ? 2 : 8; g_layers[m][l][0] = g_cells[m][l]; } }
    for (int t = 0; t < 8; ++t) Put(g_entries[t], 4, (void*)g_things[t]);
}
static void Stand(int thing, int x, int y, int layer)                                                       // the thing goes in front of the others in the cell with this place of the world
{
    int m = x >= 116, s = layer ? 3 : 1; x -= m ? 116 : 100; y -= 100; SNode*& first = g_cells[m][layer][(y >> s) * (16 >> s) + (x >> s)]; SNode* n = g_nodes + g_nodeCount++; n->Entry = g_entries[thing]; n->Next = first; first = n;
}
static int Thing(const void* thing) { int at = (const char*)thing - g_things[0]; return at >= 0 && at < (int)sizeof g_things && at % 0xc0 == 0 ? at / 0xc0 : -1; }
extern "C" void __fastcall MapsInArea(const void* tools, int, const long* area, void*** maps) { if (tools != g_tools || (char*)maps != g_tools + 0xc) Word("maps?; "); memcpy(g_area, area, 16); maps[0] = g_mapList; maps[1] = maps[2] = g_mapList + 2; }
#pragma comment(linker, "/alternatename:?GetAllThingMapsInArea@CThingSearchTools@@IBEXABVC2DBoxI@@AAV?$vector@PAVCThingMap@NThingMap@@V?$allocator@PAVCThingMap@NThingMap@@@std@@@std@@@Z=@MapsInArea@16")
extern "C" long* __fastcall ToLocal(const void* tools, int, long* local, const char* map, const long* area)
{
    if (tools != g_tools || memcmp(area, g_area, 16)) Word("area?; "); long left = map == g_maps[1] ? 116 : 100;
    for (int i = 0; i < 4; ++i) { long v = area[i] - (i & 1 ? 100 : left); local[i] = v < 0 ? 0 : v > 16 ? 16 : v; } return local;
}
#pragma comment(linker, "/alternatename:?ClipAndConvertWorldMapAreaToLocalArea@CThingSearchTools@@IBE?AVC2DBoxI@@ABVCThingMap@NThingMap@@ABV2@@Z=@ToLocal@20")
static bool Searched(int times) { return NoLookups == (unsigned long)times && SearchID == (unsigned long)(40 + times) && AT(void*, g_tools, 0xc) == (void*)g_mapList && AT(void*, g_tools, 0x10) == (void*)g_mapList; }     // the maps of the last search are forgotten
static void NewSearch() { NoLookups = 0; SearchID = 40; NoThingsScanned = 7; }
static char g_group[0x60], g_brain[0x20];
extern "C" const void* __fastcall Tools(const void* group) { Word(group == g_group ? "" : "group?; "); return g_tools; }
#pragma comment(linker, "/alternatename:?PeekThingSearchTools@CAIStateGroupBase@@IBEABVCThingSearchTools@@XZ=@Tools@4")
static float g_place[3];
extern "C" const void* __fastcall Place(const void* thing) { Word(thing == g_things[0] ? "" : "place?; "); return g_place; }
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@Place@4")
static int g_alive, g_asked, g_stopAt; static char g_target[4], g_defs[4], g_boss[4]; static void* g_action; static bool g_persistent;
extern "C" bool __fastcall StillRunnable(const void* group) { Word(group == g_group ? "" : "group?; "); return ++g_asked != g_stopAt; }
#pragma comment(linker, "/alternatename:?IsStillRunnable@CAIStateGroup_HoverHornetQueen@@IAE_NXZ=@StillRunnable@4")
extern "C" void __fastcall Terminate(void* group) { Word(group == g_group ? "end; " : "end?; "); }
#pragma comment(linker, "/alternatename:?Terminate@CAIStateGroupBase@@QAEXXZ=@Terminate@4")
extern "C" void* __fastcall ItemOf(const void* pointer) { Word(pointer == g_group + 0x14 ? "" : "pointer?; "); return g_target; }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@ItemOf@4")
extern "C" void* __fastcall MakeAction(void* self, int, void* creature, void* target) { Word(creature == g_things[0] && target == g_target ? "action; " : "action?; "); g_action = self; return self; }
#pragma comment(linker, "/alternatename:??0CCreatureAction_QueenHornetShootBabies@@QAE@AAVCThingCreatureBase@@0@Z=@MakeAction@16")
extern "C" long __fastcall Perform(void* group, int, const void* action, bool flag) { Word(group == g_group && action == g_action && !flag ? "perform; " : "perform?; "); return 1; }
#pragma comment(linker, "/alternatename:?AIAction_PerformActionAndWait@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCreatureActionBase@@_N@Z=@Perform@16")
extern "C" void __fastcall DropAction(void* action) { Word(action == g_action ? "drop; " : "drop?; "); }
#pragma comment(linker, "/alternatename:??1CCombatActionBase@@UAE@XZ=@DropAction@4")
extern "C" void* __fastcall MakeText(const char** self, int, const char* text, long n) { if (n != -1) Word("text?; "); *self = text; ++g_alive; return self; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeText@16")
extern "C" void __fastcall DropText(const char** self) { *self = "gone"; --g_alive; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@4")
extern "C" void* __fastcall Definitions() { return g_defs; }
#pragma comment(linker, "/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=@Definitions@0")
extern "C" long __fastcall IndexOf(const void* defs, int, const char* const* name) { Word(defs == g_defs ? "" : "defs?; "); return !strcmp(*name, "CREATURE_HORNET_PICNIC") ? 4321 : 1; }
#pragma comment(linker, "/alternatename:?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z=@IndexOf@12")
extern "C" bool __fastcall HasDef(const long* filter, int, const void* thing) { Word(*filter == 4321 ? "" : "filter?; "); return AT(long, thing, 0x10) == 4321; }
#pragma comment(linker, "/alternatename:??RCThingFilter_HasDefGlobalIndex@@QBE_NABVCThing@@@Z=@HasDef@12")
extern "C" bool __fastcall IsPersistent(const void* thing) { Word(thing == g_things[0] ? "" : "persistent?; "); return g_persistent; }
#pragma comment(linker, "/alternatename:?IsLevelPersistent@CThing@@QBE_NXZ=@IsPersistent@4")
extern "C" void __fastcall SetHelper(void* boss, int, const void* thing) { Word(boss == g_boss ? "helper " : "helper? "); Number(Thing(thing)); Word("; "); }
#pragma comment(linker, "/alternatename:?SetHelperCreature@CTCBoss@@QAEXAAVCThingAICreature@@@Z=@SetHelper@12")
extern "C" void __fastcall Spawn(void* group);
#pragma comment(linker, "/alternatename:@Spawn@4=?Spawn@CAIStateGroup_HoverHornetQueen@@IAEXXZ")

int main()
{
    static struct { long Type; void* Component; } map[4] = { { 0xac, g_defs }, { 0xad, g_boss }, { 0xae, g_defs }, { 0xaf, g_defs } }; g_testing = true;
    for (int c = 0; c < 32; ++c) {
        NewMaps(); memset(g_group, 0x5a, sizeof g_group); memset(g_brain, 0x5a, sizeof g_brain); Put(g_group, 4, (void*)g_brain); Put(g_brain, 0x18, (void*)g_things[0]); g_place[0] = 170.75f; g_place[1] = 163.5f;
        memset(g_things[0] + 0x20, 0, 0x24); g_things[0][0x20 + 0xad / 8] = 1 << (0xad & 7); Put(g_things[0], 0x44, (void*)map); Put(g_things[0], 0x48, (void*)(map + 3)); g_things[0][0x93] = c & 1 ? 0x04 : 0xfb; g_persistent = (c & 2) != 0;
        for (int t = 1; t < 7; ++t) { Put(g_things[t], 0x10, 4321L); Put(g_things[t], 0x6c, 0xff00001fL); g_things[t][0x91] = t == 2; g_things[t][0x92] = c & 4 ? 0xff : 0x00; Stand(t, t == 5 ? 105 : 111 + t, 104 + t, t & 1); }
        Put(g_things[3], 0x10, 4322L); Put(g_things[4], 0x6c, 0x0000001eL); Stand(6, 120, 114, 1);                                     // 1 and 6 are helpers; 2 is dead, 3 another creature, 4 no creature with a mind, 5 too far away
        g_stopAt = c >> 3; g_asked = 0; g_alive = 0; g_words[0] = 0; NewSearch(); Dirty(); Spawn(g_group); bool stays = !(c & 1) || c & 2;
        CHECK(strcmp(g_words, g_stopAt == 1 ? "end; " : g_stopAt == 2 ? "action; perform; drop; helper 1; helper 6; end; " : "action; perform; drop; helper 1; helper 6; ") == 0 && !g_blocks && !g_alive && (g_stopAt == 1 || Searched(1)));
        for (int k = 1; k < 7; ++k) { unsigned char was = c & 4 ? 0xff : 0, now = (unsigned char)g_things[k][0x92]; CHECK(now == (g_stopAt != 1 && (k == 1 || k == 6) ? (stays ? was | 0x10 : was & ~0x10) : was)); }
        if (g_stopAt != 1) CHECK(g_area[0] == 110 && g_area[1] == 103 && g_area[2] == 230 && g_area[3] == 223);
    }
    puts("0095b820_TEST PASS");
    return 0;
}
