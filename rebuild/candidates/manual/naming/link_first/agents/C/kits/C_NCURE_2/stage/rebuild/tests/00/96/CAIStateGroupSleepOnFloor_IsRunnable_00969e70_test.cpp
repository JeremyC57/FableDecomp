// Behaviour test for 0x00969E70 CAIStateGroup_SleepOnFloor::IsRunnable with the search it uses, linked with the row's object: the sleep points of the creature that nobody uses, 20 around it, are looked up; without one it is
// not runnable, otherwise one of them by the world's random numbers becomes the sleep point (+0x14).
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
extern "C" bool __fastcall IsMine(const void* const* filter, int, const void* thing) { Word(*filter == (void*)g_things[0] ? "" : "sleeper?; "); return AT(long, thing, 0x10) != 9; }
#pragma comment(linker, "/alternatename:??RCThingFilter_IsMySleepPoint@@QBE_NABVCThing@@@Z=@IsMine@12")
extern "C" bool __fastcall IsOccupied(const void*, int, const void* thing) { return AT(long, thing, 0x10) == 8; }
#pragma comment(linker, "/alternatename:??RCThingFilter_IsOccupiableOccupied@@QBE_NABVCThing@@@Z=@IsOccupied@12")
extern "C" long* __fastcall ToBox(const float* box, int, long* result) { for (int i = 0; i < 4; ++i) result[i] = (long)box[i]; return result; }
#pragma comment(linker, "/alternatename:?ToC2DBoxI@C2DBoxF@@QBE?AVC2DBoxI@@XZ=@ToBox@12")
static unsigned long g_seed; static int g_alive;
extern "C" unsigned long* __fastcall Seed(const void* group) { Word(group == g_group ? "seed; " : "group?; "); return &g_seed; }
#pragma comment(linker, "/alternatename:?GetPWorldSeed@CAIStateGroupBase@@IBEPAKXZ=@Seed@4")
extern "C" unsigned long __fastcall Turn(unsigned long value) { if (value != g_seed) Word("turn?; "); return value >> 13 | value << 19; }
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=@Turn@4")
extern "C" void* __fastcall MakePointer(void** self) { self[1] = 0; ++g_alive; return self; }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@MakePointer@4")
extern "C" const void* g_pointerSlots[];
#pragma comment(linker, "/alternatename:_g_pointerSlots=??_7?$CIntelligentPointer@VCThing@@@@6B@")
extern "C" void __fastcall DropPointer(void** self) { if (self[0] != (void*)g_pointerSlots) Word("table?; "); self[1] = (void*)1; --g_alive; }
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@DropPointer@4")
extern "C" void* __fastcall ItemOf(void* const* self) { return self[1]; }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@ItemOf@4")
extern "C" void __fastcall SetItem(void** self, int, void* item) { self[1] = item; }
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
extern "C" bool __fastcall IsRunnable(void* group);
#pragma comment(linker, "/alternatename:@IsRunnable@4=?IsRunnable@CAIStateGroup_SleepOnFloor@@UAE_NXZ")

int main()
{
    NewMaps(); memset(g_group, 0x5a, sizeof g_group); memset(g_brain, 0x5a, sizeof g_brain); Put(g_group, 4, (void*)g_brain); Put(g_brain, 0x18, (void*)g_things[0]); g_place[0] = 121.5f; g_place[1] = 95.25f; g_testing = true;
    Put(g_things[1], 0x10, 9L); Put(g_things[2], 0x10, 8L); Stand(1, 105, 101, 0); Stand(2, 106, 101, 0); Stand(3, 118, 115, 0); Stand(4, 104, 105, 0); Stand(5, 120, 114, 1); Stand(5, 120, 101, 0); Stand(6, 109, 112, 0); Stand(7, 100, 110, 1);
    long none[4] = { 1, 2, 3, 4 }; int i, seen[8] = { 0 }; NewSearch(); g_seed = 3;
    for (i = 0; i < 400; ++i) {
        unsigned long seed = g_seed * 0x24a1 + 0x24df; seed = seed >> 13 | seed << 19; static const int order[5] = { 4, 6, 7, 5, 3 }; g_words[0] = 0;            // cells of 2 of the first map, its cells of 8, then the second map
        Dirty(); CHECK(IsRunnable(g_group) && strcmp(g_words, "seed; ") == 0 && g_seed == seed && !g_blocks && !g_alive && Searched(i + 1));
        int at = Thing(AT(void*, g_group, 0x18)); CHECK(at == order[seed % 5]); ++seen[at];
    }
    CHECK(seen[3] && seen[4] && seen[5] && seen[6] && seen[7] && g_area[0] == 101 && g_area[1] == 75 && g_area[2] == 141 && g_area[3] == 115);
    for (i = 3; i < 8; ++i) Put(g_things[i], 0x10, (long)(8 + i % 2)); g_seed = 77; g_words[0] = 0; Dirty(); CHECK(!IsRunnable(g_group) && !g_words[0] && g_seed == 77 && !g_blocks && !g_alive); (void)none;
    puts("00969E70_TEST PASS");
    return 0;
}
