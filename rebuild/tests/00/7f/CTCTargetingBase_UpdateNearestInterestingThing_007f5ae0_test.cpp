// Behaviour test for 0x007F5AE0, CTCTargetingBase::UpdateNearestInterestingThing: once in FPS frames (by the thing's id) the new target is the override thing when it is nearer than 4, else the nearest physical thing (type flags 3, both bits) in the box of 4 that passes the filters, alive, in the same volume and on the same navigation layer; a target that is still seen in the box stays unless a creature (type 2) was found. Runs the row's object with its copy of the search.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(const void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
// the thing: type number +0x10, unique id +0x18, type flags +0x6C, life and scan bits +0x91; the rest belongs to the test
enum { ALIVE_AND_SCANNED = 0x0C };
struct Thing { char Object[0x1A0]; float Pos[3]; bool Pass; void* Mapwho[0x20]; bool Seen; };
static Thing g_things[24]; static int g_count;
static const unsigned long g_flags[] = { 0, 1, 3, 7, 0xB, 0xE, 0xF, 0x17, 0x1E, 0x1F, 0x47, 0x80, 0x87, 0x800, 0x805, 0x806, 0x807, 0x887, 0x1F | 0x800, 0x8007, 0xFFFFFFFFu, 0xFFFFF7FFu, 0xFFFFFF7Fu, 0xFFFFFFEFu };
static void MakeThing(Thing* t, unsigned long flags) { memset(t, 0, sizeof *t); At<unsigned long>(t, 0x6C) = flags; At<unsigned char>(t, 0x91) = ALIVE_AND_SCANNED; t->Pass = true; }
extern "C" const float* __fastcall PositionOf(const Thing* t) { return t->Pos; }
// a world of two maps side by side, 16 x 16 each, with two layers of cells (2 and 8 units wide); a thing stands in one or two cells
struct Node { void* Who; Node* Next; Node* Previous; void* Cell; };
struct Level { long Size, Width, Height, ScaleShift, Things; }; struct Layer { long Size, ScaleShift; unsigned long Used, Unused; };
struct Vec { char* First; char* Last; char* End; }; struct Box { long X0, Y0, X1, Y1; };
struct Map { void* Table; Vec Levels; void* Manager; Vec Cells; Box Area; long Things; };
static Node* g_cells[2][2][64]; static Node g_nodes[64]; static int g_used; static Level g_levels[2]; static Vec g_rows[2][2]; static Map g_maps[2]; static Map* g_list[2];
extern "C" { Layer g_layers[2] = { { 2, 1, 0, 0 }, { 8, 3, 0, 0 } }; long g_maxLayers = 2; unsigned long g_lookups, g_scanned = 7, g_searchID; }
#pragma comment(linker, "/alternatename:?LayerInfo@NThingMap@@3QBVCLayerInfo@1@B=_g_layers")
#pragma comment(linker, "/alternatename:?MaxLayers@NThingMap@@3JA=_g_maxLayers")
#pragma comment(linker, "/alternatename:?NoLookups@CThingSearchTools@@2KA=_g_lookups")
#pragma comment(linker, "/alternatename:?NoThingsScanned@CThingSearchTools@@2KA=_g_scanned")
#pragma comment(linker, "/alternatename:?SearchID@CThingSearchTools@@2KA=_g_searchID")
static char g_tools[0x18]; static int g_searches; static Box g_area;
extern "C" void __fastcall MapsInArea(const void* tools, void*, const Box* area, Vec* maps) { CHECK(tools == g_tools && maps == (Vec*)(g_tools + 0xC) && maps->First == maps->Last); ++g_searches; g_area = *area; maps->First = (char*)g_list; maps->Last = maps->End = (char*)(g_list + 2); }
#pragma comment(linker, "/alternatename:?GetAllThingMapsInArea@CThingSearchTools@@IBEXABVC2DBoxI@@AAV?$vector@PAVCThingMap@NThingMap@@V?$allocator@PAVCThingMap@NThingMap@@@std@@@std@@@Z=@MapsInArea@16")
static Box Clip(const Map* map, const Box& a) { Box r = { a.X0 > map->Area.X0 ? a.X0 : map->Area.X0, a.Y0 > map->Area.Y0 ? a.Y0 : map->Area.Y0, a.X1 < map->Area.X1 ? a.X1 : map->Area.X1, a.Y1 < map->Area.Y1 ? a.Y1 : map->Area.Y1 }; if (r.X0 >= r.X1 || r.Y0 >= r.Y1) { Box none = { 0, 0, 0, 0 }; return none; } r.X0 -= map->Area.X0; r.X1 -= map->Area.X0; r.Y0 -= map->Area.Y0; r.Y1 -= map->Area.Y0; return r; }
extern "C" Box* __fastcall ClipToMap(const void* tools, void*, Box* result, const Map* map, const Box* area) { CHECK(tools == g_tools); *result = Clip(map, *area); return result; }
#pragma comment(linker, "/alternatename:?ClipAndConvertWorldMapAreaToLocalArea@CThingSearchTools@@IBE?AVC2DBoxI@@ABVCThingMap@NThingMap@@ABV2@@Z=@ClipToMap@20")
static void Hang(Thing* t, int layer, int x, int y) { int m = x >= 16, s = (int)g_layers[layer].ScaleShift, w = 16 >> s; Node** cell = &g_cells[m][layer][(y >> s) * w + ((x & 15) >> s)]; Node* n = &g_nodes[g_used++]; n->Who = t->Mapwho; n->Next = *cell; *cell = n; }
static void ClearMaps()
{
    memset(g_cells, 0, sizeof g_cells); memset(g_tools, 0, sizeof g_tools); g_used = 0; g_searches = 0;
    for (int l = 0; l < 2; ++l) { g_levels[l].Size = 16; g_levels[l].Width = g_levels[l].Height = 16 >> g_layers[l].ScaleShift; }
    for (int m = 0; m < 2; ++m) { Map& p = g_maps[m]; g_list[m] = &p; p.Levels.First = (char*)g_levels; p.Levels.Last = p.Levels.End = (char*)(g_levels + 2); for (int k = 0; k < 2; ++k) { g_rows[m][k].First = (char*)g_cells[m][k]; g_rows[m][k].Last = g_rows[m][k].End = (char*)(g_cells[m][k] + 64); } p.Cells.First = (char*)g_rows[m]; p.Cells.Last = p.Cells.End = (char*)(g_rows[m] + 2); p.Area.X0 = 16 * m; p.Area.X1 = 16 * m + 16; p.Area.Y0 = 0; p.Area.Y1 = 16; }
}
// Mapwho: the thing +0x04, the number of the last search +0x4C
static Thing* Put(unsigned long flags, int x, int y, float z) { Thing* t = &g_things[g_count++]; MakeThing(t, flags); t->Pos[0] = (float)x; t->Pos[1] = (float)y; t->Pos[2] = z; At<void*>(t->Mapwho, 4) = t; At<unsigned long>(t->Mapwho, 0x4C) = g_searchID - Random(3); int layer = Random(2); Hang(t, layer, x, y); if (Random(2)) Hang(t, layer, (x + 2) & 31, y); return t; }
static void RandomThings(int n) { ClearMaps(); g_count = 0; while (n-- > 0) { Thing* t = Put(g_flags[Random(sizeof g_flags / 4)], Random(32), Random(16), 0.25f * Random(40)); t->Pass = Random(4) != 0; } }
// what the search has to hand on, in its order: everything with all bits of the mask, each thing once, that passes the filter
static int Wanted(Box area, unsigned long mask, Thing** found)
{
    int n = 0, i; for (i = 0; i < g_count; ++i) g_things[i].Seen = false;
    for (int m = 0; m < 2; ++m) { Box b = Clip(&g_maps[m], area); if (b.X1 == 0) continue; for (int l = 0; l < 2; ++l) { int s = (int)g_layers[l].ScaleShift; for (long y = b.Y0 >> s; y <= (b.Y1 - 1) >> s; ++y) for (long x = b.X0 >> s; x <= (b.X1 - 1) >> s; ++x) for (Node* p = g_cells[m][l][y * (16 >> s) + x]; p; p = p->Next) { Thing* t = (Thing*)At<void*>(p->Who, 4); if (t->Seen) continue; t->Seen = true; if ((At<unsigned long>(t, 0x6C) & mask) == mask && t->Pass) found[n++] = t; } } }
    return n;
}
static float Square(const float* a, const float* b) { float x = a[0] - b[0], y = a[1] - b[1], z = a[2] - b[2]; return x * x + y * y + z * z; }
static Thing* Nearest(const float* from, Box area, unsigned long mask) { Thing* found[24]; int n = Wanted(area, mask, found); Thing* best = 0; for (int i = 0; i < n; ++i) if (!best || !(Square(best->Pos, from) < Square(found[i]->Pos, from))) best = found[i]; return best; }
static void After(int searches, unsigned long before) { CHECK(g_searches == searches && g_searchID == before + searches && g_lookups == (unsigned long)searches && g_scanned == (searches ? 0ul : 7ul)); CHECK(At<char*>(g_tools, 0x10) == At<char*>(g_tools, 0x0C)); for (int i = 0; i < g_count; ++i) CHECK(At<unsigned long>(g_things[i].Mapwho, 0x4C) <= g_searchID); g_lookups = 0; g_scanned = 7; }
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@PositionOf@4")
static char g_self[0x40]; static Thing g_parent, g_old, g_override; static long g_frame; static bool g_volume, g_layer, g_fov; static char g_world[4], g_worldMap[4]; static void* g_worldTable[16]; static Thing* g_set; static int g_sets, g_navs, g_volumes, g_fovs; static Thing* g_found;
extern "C" long g_fps; long g_fps = 1;
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_g_fps")
extern "C" const void* __fastcall Tools(const void* self) { CHECK(self == g_self); return g_tools; }
#pragma comment(linker, "/alternatename:?PeekThingSearchTools@CTCBase@@IBEABVCThingSearchTools@@XZ=@Tools@4")
extern "C" void* __fastcall World(const void* self) { CHECK(self == g_self); return g_world; }
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=@World@4")
extern "C" long __fastcall Frame() { return g_frame; }
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@Frame@0")
static void* __fastcall WorldMap(void* world) { CHECK(world == g_world); return g_worldMap; }
extern "C" long __fastcall NavigationLayer(const void* map, void*, const float* pos, const void* thing) { CHECK(map == g_worldMap && thing == 0); ++g_navs; if (pos == g_parent.Pos) return 5; CHECK(g_found && pos == g_found->Pos); return g_layer ? 5 : 6; }
#pragma comment(linker, "/alternatename:?GetNavigationLayerAt@CWorldMap@@QBEJABVC3DVector@@PBVCThing@@@Z=@NavigationLayer@16")
extern "C" Thing* __fastcall Item(const void* pointer) { return At<Thing*>(pointer, 4); }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@4")
extern "C" void __fastcall SetTarget(void* self, void*, Thing* t) { CHECK(self == g_self); ++g_sets; g_set = t; }
#pragma comment(linker, "/alternatename:?SetPNearestInterestingThing@CTCTargetingBase@@IAEXPAVCThing@@@Z=@SetTarget@12")
extern "C" bool __fastcall InFov(const void* creature, void*, const Thing* t, bool head) { CHECK(creature == &g_parent && t == &g_old && !head); ++g_fovs; return g_fov; }
#pragma comment(linker, "/alternatename:?IsThingInFOV@CThingCreatureBase@@QBE_NABVCThing@@_N@Z=@InFov@16")
extern "C" bool __fastcall Contains(const Box* b, void*, const long* p) { return p[0] >= b->X0 && p[1] >= b->Y0 && p[0] < b->X1 && p[1] < b->Y1; }
#pragma comment(linker, "/alternatename:?ContainsPoint@C2DBoxI@@QBE_NABVC2DCoordI@@@Z=@Contains@12")
extern "C" void* __fastcall MakeVolume(void* f, void*, const Thing* t, bool b) { CHECK(t == &g_parent && !b); return f; }
#pragma comment(linker, "/alternatename:??0CThingFilter_IsInSameVolumeContextAsThing@@QAE@ABVCThing@@_N@Z=@MakeVolume@16")
extern "C" bool __fastcall SameVolume(const void*, void*, const Thing* t) { CHECK(t == g_found); ++g_volumes; return g_volume; }
#pragma comment(linker, "/alternatename:??RCThingFilter_IsInSameVolumeContextAsThing@@QBE_NABVCThing@@@Z=@SameVolume@12")
// each filter looks at one bit of the thing's own answer, and no filter may see a thing that is not a physical thing
static int g_answer[24]; static bool Ask(int n, const Thing* t) { int i = t - g_things; CHECK(i >= 0 && i < g_count && (At<unsigned long>(t, 0x6C) & 3) == 3); CHECK((g_answer[i] & ((1 << n) - 1)) == (1 << n) - 1); return (g_answer[i] >> n & 1) != 0; }
extern "C" bool __fastcall Interesting(const void* f, void*, const Thing* t) { CHECK(At<Thing*>(f, 0) == &g_parent); return Ask(0, t); }
extern "C" bool __fastcall CreatureFov(const void* f, void*, const Thing* t) { CHECK(At<Thing*>(f, 0) == &g_parent && !At<bool>(f, 4)); return Ask(1, t); }
extern "C" bool __fastcall Perceptible(const void*, void*, const Thing* t) { return Ask(2, t); }
#pragma comment(linker, "/alternatename:??RCThingFilter_IsInterestingToCreature@@QBE_NABVCThing@@@Z=@Interesting@12")
#pragma comment(linker, "/alternatename:??RCThingFilter_IsInCreatureFOV@@QBE_NABVCThing@@@Z=@CreatureFov@12")
#pragma comment(linker, "/alternatename:??RCThingFilter_IsPerceptible@@QBE_NABVCThing@@@Z=@Perceptible@12")
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?UpdateNearestInterestingThing@CTCTargetingBase@@MAEXXZ")
int main()
{
    g_searchID = 10; g_worldTable[0x34 / 4] = (void*)WorldMap; At<void**>(g_world, 0) = g_worldTable; int n, reached[6] = { 0 };
    for (n = 0; n < 30000; ++n) {
        static const long fps[] = { 1, 3, 60 }; static const float far_off[] = { 0, 3, 3.75f, 4, 5 };
        RandomThings(Random(9)); for (int i = 0; i < g_count; ++i) { g_answer[i] = Random(4) ? 7 : Random(8); g_things[i].Pass = g_answer[i] == 7; At<unsigned char>(&g_things[i], 0x10) = (unsigned char)Random(4); if (Random(6) == 0) At<unsigned char>(&g_things[i], 0x91) |= 1; }
        MakeThing(&g_parent, 0xF); g_parent.Pos[0] = Random(140) * 0.25f - 2; g_parent.Pos[1] = Random(80) * 0.25f - 2; g_parent.Pos[2] = 3; __int64 id = ((__int64)(Random(9) - 4) << 32) + Random(200) - 100; At<__int64>(&g_parent, 0x18) = id;
        MakeThing(&g_old, 3); g_old.Pos[0] = g_parent.Pos[0] + Random(14) - 7; g_old.Pos[1] = g_parent.Pos[1] + Random(14) - 7; MakeThing(&g_override, 3); memcpy(g_override.Pos, g_parent.Pos, 12); g_override.Pos[Random(2)] += far_off[Random(5)]; g_override.Pos[2] = 99;
        bool old = Random(3) != 0, over = Random(4) == 0, ignore = Random(8) == 0; g_volume = Random(4) != 0; g_layer = Random(4) != 0; g_fov = Random(4) != 0; g_frame = Random(300) - 100; g_fps = fps[Random(3) ? 0 : Random(3)];
        memset(g_self, 0, sizeof g_self); At<Thing*>(g_self, 4) = &g_parent; At<bool>(g_self, 0xC) = ignore; At<Thing*>(g_self, 0xD + 4) = old ? &g_old : 0; At<Thing*>(g_self, 0x15 + 4) = over ? &g_override : 0;
        long cx = (long)g_parent.Pos[0], cy = (long)g_parent.Pos[1]; Box area = { cx - 4, cy - 4, cx + 4, cy + 4 }; Thing* want = 0; int sets = 0, searches = 0, volumes = 0, navs = 0, fovs = 0; g_found = 0;
        float dx = g_override.Pos[0] - g_parent.Pos[0], dy = g_override.Pos[1] - g_parent.Pos[1];
        if ((id + g_frame) % g_fps == 0 && !ignore) {
            if (over && dx * dx + dy * dy < 16) { want = &g_override; sets = 1; ++reached[0]; }
            else {
                searches = 1; want = g_found = Nearest(g_parent.Pos, area, 3);
                if (want && !(At<unsigned char>(want, 0x91) & 1)) { volumes = 1; if (g_volume) navs = 2; if (!g_volume || !g_layer) want = 0; else ++reached[1]; }
                long o[2] = { (long)g_old.Pos[0], (long)g_old.Pos[1] }; sets = 1; if (old && !(want && At<unsigned char>(want, 0x10) == 2)) { fovs = 1; if (g_fov && Contains(&area, 0, o)) { sets = 0; ++reached[2]; } else ++reached[3]; } else ++reached[4];
            }
        } else ++reached[5];
        g_sets = g_volumes = g_navs = g_fovs = 0; unsigned long before = g_searchID; Function(g_self); CHECK(g_sets == sets && (!sets || g_set == want)); CHECK(g_volumes == volumes && g_navs == navs && g_fovs == fovs); After(searches, before); if (searches) CHECK(!memcmp(&g_area, &area, sizeof area));
    }
    for (n = 0; n < 6; ++n) CHECK(reached[n] > 100);
    ClearMaps(); g_count = 0; Put(1, 9, 9, 3); Thing* far_one = Put(3, 11, 9, 3); Put(0xE, 9, 9, 3);      // the nearer ones are not physical things
    memset(g_self, 0, sizeof g_self); At<Thing*>(g_self, 4) = &g_parent; g_parent.Pos[0] = g_parent.Pos[1] = 9; for (n = 0; n < 3; ++n) g_answer[n] = 7; g_fps = 1; g_volume = g_layer = true; g_found = far_one; g_set = 0; Function(g_self); CHECK(g_set == far_one);
    printf(g_fails ? "007f5ae0_TEST FAIL\n" : "007f5ae0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
