// Behaviour test for 0x0049BE90 CParticleEnvironmentInteraction::IsParticleCollidingAt with the search it uses, linked with the row's object: the nearest hit of the way on a mesh within 2 of the place, else the ground under
// the start or under the end; without a world the ground is at height 0.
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
extern "C" { char* g_game; }
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_game")
static char g_self[8], g_world[0x40], g_gameBody[0x30], g_ground[4], g_physics[8][4]; static float g_hits[8][7]; static bool g_hit[8]; static int g_meshes, g_mesh; static float g_from[3], g_to[3], g_heights[2]; static const float g_up[3] = { 0.25f, 0.5f, 0.75f };
extern "C" bool __fastcall HasMesh(const void*, int, const void* thing) { return AT(long, thing, 0x10) != 9; }
#pragma comment(linker, "/alternatename:??RCThingFilter_HasPhysicsMesh@@QBE_NABVCThing@@@Z=@HasMesh@12")
extern "C" void* __fastcall MeshOf(const char* physics, int, long* mesh) { g_mesh = (physics - g_physics[0]) / 4; mesh[0] = g_mesh; ++g_meshes; Word("mesh "); Number(g_mesh); Word("; "); return mesh; }
#pragma comment(linker, "/alternatename:?GetPhysicsMeshObject@CTCPhysicsBase@@QBE?AVCPhysicsMeshObject@@XZ=@MeshOf@12")
extern "C" void __fastcall DropMesh(long* mesh) { if (mesh[0] != g_mesh) Word("drop?; "); mesh[0] = -1; --g_meshes; }
#pragma comment(linker, "/alternatename:??1CPhysicsMeshObject@@UAE@XZ=@DropMesh@4")
extern "C" bool __fastcall Meets(const long* mesh, int, const float* from, const float* to, float* data) { if (memcmp(from, g_from, 12) || memcmp(to, g_to, 12)) Word("way?; "); if (g_hit[mesh[0]]) memcpy(data, g_hits[mesh[0]], 28); return g_hit[mesh[0]]; }
#pragma comment(linker, "/alternatename:?GetPointIntersectionFromTo@CPhysicsMeshObject@@QBE_NABVC3DVector@@0AAVCMeshIntersectionData@@@Z=@Meets@20")
static void* __fastcall MapOf(void* world) { Word(world == g_world ? "" : "world?; "); return g_ground; }
extern "C" float __fastcall GroundAt(const void* map, int, const float* place) { Word(map == g_ground ? "" : "ground?; "); return memcmp(place, g_from, 12) ? memcmp(place, g_to, 12) ? 555.0f : g_heights[1] : g_heights[0]; }
#pragma comment(linker, "/alternatename:?GetGroundSizeZAt@CWorldMap@@QBEMABVC3DVector@@@Z=@GroundAt@12")
static float g_normalAt[3];
extern "C" void* __fastcall NormalAt(const void* map, int, float* result, const float* place) { Word(map == g_ground ? "normal; " : "normal?; "); memcpy(g_normalAt, place, 12); memcpy(result, g_up, 12); return result; }
#pragma comment(linker, "/alternatename:?GetGroundFaceNormalAt@CWorldMap@@QBE?AVC3DVector@@ABV2@@Z=@NormalAt@16")
extern "C" bool __fastcall Collides(const void* self, int, const float* place, const float* way, bool meshes, float* hit, float* normal, bool* ground);
#pragma comment(linker, "/alternatename:@Collides@32=?IsParticleCollidingAt@CParticleEnvironmentInteraction@@UBE_NABVC3DVector@@0_NAAV2@2AA_N@Z")
static float g_place[3], g_normal[3]; static unsigned char g_onGround;
static bool Run(bool meshes, float ground, float groundAtEnd)
{
    static const float way[3] = { 1.5f, -0.5f, 2.0f }; for (int i = 0; i < 3; ++i) g_to[i] = g_from[i] + way[i]; g_heights[0] = ground; g_heights[1] = groundAtEnd; memset(g_place, 0x5a, 12); memset(g_normal, 0x5a, 12); g_onGround = 0x5a; g_words[0] = 0; g_meshes = 0;
    Dirty(); return Collides(g_self, 0, g_from, way, meshes, g_place, g_normal, (bool*)&g_onGround);
}
static bool Is(const float* v, float x, float y, float z) { return v[0] == x && v[1] == y && v[2] == z; }
static bool Free() { static const float none[1] = { 0 }; long pattern = 0x5a5a5a5a; for (int i = 0; i < 3; ++i) if (memcmp(g_place + i, &pattern, 4) || memcmp(g_normal + i, &pattern, 4)) return false; (void)none; return true; }

int main()
{
    static void* table[0x10]; for (int t = 0; t < 0x10; ++t) table[t] = (void*)UnusedSlot; table[0x34 / 4] = (void*)MapOf; g_testing = true;
    NewMaps(); NewSearch(); Put(g_world, 0, (void*)table); g_game = g_gameBody; Put(g_game, 0x24, (void*)g_world); Put(g_world, 0x20, (void*)g_tools); Put(g_self, 4, (void*)g_world); g_from[0] = 108.75f; g_from[1] = 106.25f; g_from[2] = 10.0f;
    for (int k = 0; k < 8; ++k) { Put(g_things[k], 0x60, (void*)g_physics[k]); for (int j = 0; j < 7; ++j) g_hits[k][j] = 10.0f * k + j; }
    Stand(3, 107, 105, 0); Stand(1, 108, 106, 0); Stand(2, 109, 107, 0); Put(g_things[2], 0x10, 9L); Stand(4, 114, 106, 0); g_hits[1][6] = 4.0f; g_hits[3][6] = 6.0f; g_hits[5][6] = 1.0f; Stand(5, 109, 106, 0);
    g_hit[1] = g_hit[3] = g_hit[4] = true;                                                                       // 5 has a mesh that the way does not meet, 2 none, 4 is too far
    CHECK(Run(true, 0, 0) && strcmp(g_words, "mesh 3; mesh 5; mesh 1; ") == 0 && Is(g_place, 10, 11, 12) && Is(g_normal, -13, -14, -15) && g_onGround == 0 && !g_blocks && !g_meshes && Searched(1) && g_area[0] == 106 && g_area[1] == 104 && g_area[2] == 110 && g_area[3] == 108);
    g_hits[1][6] = 3.0e+38f; g_hits[3][6] = 3.402823466e+38f; CHECK(Run(true, 50, 50) && Is(g_place, 10, 11, 12) && !g_onGround); g_hit[1] = false; CHECK(!Run(true, 0, 0) && Free() && !g_onGround); g_hit[1] = true;     // the greatest number is no hit
    g_hits[3][6] = 5.0f; g_hits[1][6] = 6.0f; CHECK(Run(true, 50, 50) && Is(g_place, 30, 31, 32) && Is(g_normal, -33, -34, -35) && !g_onGround && !g_blocks);
    g_hit[1] = g_hit[3] = false; CHECK(!Run(true, 9, 11) && Free() && !g_onGround && !g_blocks && !g_meshes && strcmp(g_words, "mesh 3; mesh 5; mesh 1; ") == 0);
    CHECK(!Run(false, 9.5f, 11.5f) && Free() && !g_onGround && !g_words[0] && Searched(5));
    CHECK(Run(false, 10.0f, 0) && Is(g_place, 108.75f, 106.25f, 10.0f) && Is(g_normal, 0.25f, 0.5f, 0.75f) && Is(g_normalAt, 108.75f, 106.25f, 10.0f) && g_onGround == 1 && strcmp(g_words, "normal; ") == 0);
    CHECK(Run(false, 12.5f, 20.0f) && Is(g_place, 108.75f, 106.25f, 12.5f) && g_onGround == 1);
    CHECK(Run(false, 9.0f, 12.0f) && Is(g_place, 110.25f, 105.75f, 9.0f) && Is(g_normal, 0.25f, 0.5f, 0.75f) && Is(g_normalAt, 110.25f, 105.75f, 9.0f) && g_onGround == 1);
    Put(g_self, 4, 0L); CHECK(!Run(true, 50, 50) && Free() && !g_onGround && !g_words[0]);
    g_from[2] = 0.0f; CHECK(!Run(true, 50, 50) && Free() && !g_onGround);
    g_from[2] = -0.5f; CHECK(Run(false, 50, 50) && Is(g_place, 108.75f, 106.25f, 0) && Is(g_normal, 0, 0, 1) && g_onGround == 1 && !g_words[0]);
    puts("0049be90_TEST PASS");
    return 0;
}
