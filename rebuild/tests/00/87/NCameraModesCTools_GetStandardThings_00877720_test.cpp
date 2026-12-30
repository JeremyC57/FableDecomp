// Behaviour test for 0x00877720 NCameraModes::CTools::GetStandardThings with the search it uses, linked with the row's object: the list is emptied, then the buildings (type 3) and after them the things of type 5 are added
// whose sphere meets the sphere asked for, each once, out of the cells of the rough maps under the square around the place.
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
static char g_world[0x40], g_manager[0x80]; static void* g_camera = g_manager;
extern "C" bool __fastcall IsOfType(const long* filter, int, const char* thing) { return AT(long, thing, 0x10) == *filter; }
#pragma comment(linker, "/alternatename:??RCThingFilter_IsOfType@@QBE_NABVCThing@@@Z=@IsOfType@12")
extern "C" void __fastcall Bounds(const char* physics, int, float* centre, float* radius) { memcpy(centre, physics, 12); *radius = AT(float, physics, 12); }
#pragma comment(linker, "/alternatename:?GetBoundingInfo@CTCPhysicsBase@@QBEXAAVC3DVector@@AAM@Z=@Bounds@16")
static float g_physics[8][4]; static struct SLink { SLink* Next; SLink* Previous; void* Thing; }* g_list;
static void Make(int thing, long type, float x, float y, float z, float radius) { Put(g_things[thing], 0x10, type); Put(g_things[thing], 0x60, (void*)g_physics[thing]); Put(g_things[thing], 0x6c, 0xffff0047L); g_physics[thing][0] = x; g_physics[thing][1] = y; g_physics[thing][2] = z; g_physics[thing][3] = radius; }
static void NewList() { g_list = (SLink*)malloc(12); g_list->Next = g_list->Previous = g_list; }
static void Append(void* thing) { SLink* n = (SLink*)malloc(12); n->Thing = thing; n->Next = g_list; n->Previous = g_list->Previous; n->Previous->Next = n; g_list->Previous = n; }
static bool ListIs(const char* want) { char got[40]; int n = 0; SLink* before = g_list; for (SLink* l = g_list->Next; l != g_list && n < 30; before = l, l = l->Next) { if (l->Previous != before) return false; int t = Thing(l->Thing); got[n++] = t < 0 ? '?' : (char)('0' + t); } got[n] = 0; Word("list "); Word(got); return !strcmp(got, want) && g_list->Previous == before; }
static void SetUp()
{
    NewMaps(); memset(g_world, 0x5a, sizeof g_world); memset(g_manager, 0x5a, sizeof g_manager); Put(g_manager, 0x74, (void*)g_world); Put(g_world, 0x20, (void*)g_tools);
    Make(0, 5, 108, 106, 10, 1); Stand(0, 108, 106, 0);                                 // near
    Make(1, 3, 112, 106, 10, 2.5f); Stand(1, 112, 106, 0); Stand(1, 112, 106, 1);       // near, a building in two layers
    Make(2, 3, 110, 109, 18, 1); Stand(2, 110, 109, 0);                                 // too high
    Make(3, 4, 111, 107, 10, 1); Stand(3, 111, 107, 0);                                 // of another type
    Make(4, 3, 117, 105, 10, 3); Stand(4, 117, 105, 0);                                 // on the second map, reached by its own size
    Make(5, 5, 111, 108, 10, 1); Stand(5, 101, 115, 0);                                 // near, but filed in a cell outside of the area
    Make(6, 5, 105, 105, 10, 0.5f); Stand(6, 105, 105, 0);                              // in the area, outside of the sphere
}
extern "C" void __fastcall Get(const void* tools, int, void* list, const float* origin, float radius);
#pragma comment(linker, "/alternatename:@Get@20=?GetStandardThings@CTools@NCameraModes@@QBEXAAV?$list@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@ABVC3DVector@@M@Z")

int main()
{
    static const float origin[3] = { 110.75f, 106.5f, 10.25f }; g_testing = true; SetUp(); NewSearch(); NewList(); Append(g_things[7]); Append(g_things[2]);
    Dirty(); Get(&g_camera, 0, &g_list, origin, 4.5f);
    CHECK(ListIs("10") && Searched(2) && !NoThingsScanned && g_blocks == 3 && g_area[0] == 106 && g_area[1] == 102 && g_area[2] == 114 && g_area[3] == 110);
    g_words[0] = 0; Dirty(); Get(&g_camera, 0, &g_list, origin, 0.5f); CHECK(ListIs("1") && Searched(4) && g_blocks == 2);
    static const float edge[3] = { 116.0f, 105.0f, 10.0f }; g_words[0] = 0; Dirty(); Get(&g_camera, 0, &g_list, edge, 3.0f); CHECK(ListIs("14") && Searched(6) && g_blocks == 3);
    static const float away[3] = { 110.75f, 106.5f, 500.0f };                                              // nothing there: the list ends up empty; every case with every filling of the stack
    for (int k = 0; k < 12; ++k) {
        g_words[0] = 0; Dirty(); Get(&g_camera, 0, &g_list, k % 4 == 2 ? edge : k % 4 == 3 ? away : origin, k % 4 == 0 ? 4.5f : k % 4 == 1 ? 0.5f : 3.0f);
        CHECK(ListIs(k % 4 == 0 ? "10" : k % 4 == 1 ? "1" : k % 4 == 2 ? "14" : "") && Searched(8 + 2 * k) && g_blocks == (k % 4 == 1 ? 2 : k % 4 == 3 ? 1 : 3));
    }
    puts("00877720_TEST PASS");
    return 0;
}
