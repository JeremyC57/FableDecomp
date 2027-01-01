// Behaviour test for 0x007F68B0, CTCTargetingAI::GetPBestCreatureForInteractionType: the nearest AI creature (type flags 0x1F, all five bits) in the box of (long)sight radius round the targeting thing that passes the three filters. The sight radius comes from the component 0x34 of the thing. Runs the row's object with its copy of the search.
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
static char g_self[0x40]; static Thing g_parent; static int g_type; static float g_sight; static int g_asked[3]; static char g_eyes[4];
extern "C" const void* __fastcall Tools(const void* self) { CHECK(self == g_self); return g_tools; }
#pragma comment(linker, "/alternatename:?PeekThingSearchTools@CTCBase@@IBEABVCThingSearchTools@@XZ=@Tools@4")
extern "C" float __fastcall Sight(const void* eyes) { CHECK(eyes == g_eyes); return g_sight; }
#pragma comment(linker, "/alternatename:?GetSightRadius@CTCPerceiveThing@@QBEMXZ=@Sight@4")
// each filter looks at one bit of the thing's own answer, and no filter may see a thing that is not an AI creature
static int g_answer[24]; static bool Ask(int n, const Thing* t) { int i = t - g_things; CHECK(i >= 0 && i < g_count && (At<unsigned long>(t, 0x6C) & 0x1F) == 0x1F); CHECK((g_answer[i] & ((1 << n) - 1)) == (1 << n) - 1); ++g_asked[n]; return (g_answer[i] >> n & 1) != 0; }
extern "C" bool __fastcall Available(const void* f, void*, const Thing* t) { CHECK(At<Thing*>(f, 0) == &g_parent && At<int>(f, 4) == g_type); return Ask(0, t); }
extern "C" bool __fastcall Aware(const void* f, void*, const Thing* t) { CHECK(At<Thing*>(f, 0) == &g_parent); return Ask(1, t); }
extern "C" bool __fastcall Incapacitated(const void*, void*, const Thing* t) { return !Ask(2, t); }
#pragma comment(linker, "/alternatename:??RCThingFilter_IsAvailableForCreatureInteraction@@QBE_NABVCThingAICreature@@@Z=@Available@12")
#pragma comment(linker, "/alternatename:??RCThingFilter_IsAICreatureAwareOf@@QBE_NABVCThingCreatureBase@@@Z=@Aware@12")
#pragma comment(linker, "/alternatename:??RCThingFilter_IsIncapacitated@@QBE_NABVCThing@@@Z=@Incapacitated@12")
extern "C" Thing* __fastcall Function(const void* self, void*, int type);
#pragma comment(linker, "/alternatename:@Function@12=?GetPBestCreatureForInteractionType@CTCTargetingAI@@UBEPAVCThingCreatureBase@@W4ECreatureInteractionType@@@Z")
struct Part { int Type; void* Component; }; static Part g_parts[9];
static void Parent(float x, float y, float sight)
{
    MakeThing(&g_parent, 0x1F); g_parent.Pos[0] = x; g_parent.Pos[1] = y; g_parent.Pos[2] = 3; At<Thing*>(g_self, 4) = &g_parent; g_type = Random(9); g_sight = sight;
    int below = Random(5), above = Random(5); for (int i = 0; i < below + 1 + above; ++i) { g_parts[i].Type = 0x34 + 3 * (i - below); g_parts[i].Component = i == below ? g_eyes : (void*)0x66; }
    At<Part*>(&g_parent, 0x44) = g_parts; At<Part*>(&g_parent, 0x48) = g_parts + below + 1 + above; At<unsigned long>(&g_parent, 0x24) = 1u << (0x34 - 32);
}
int main()
{
    g_searchID = 10; int n;
    for (n = 0; n < 4000; ++n) {
        RandomThings(Random(12)); float x = Random(140) * 0.25f - 2, y = Random(80) * 0.25f - 2, sight = Random(50) * 0.25f; Parent(x, y, sight);
        for (int i = 0; i < g_count; ++i) { g_answer[i] = Random(3) ? 7 : Random(8); g_things[i].Pass = g_answer[i] == 7; }
        long r = (long)sight, cx = (long)x, cy = (long)y; Box area = { cx - r, cy - r, cx + r, cy + r }; Thing* want = Nearest(g_parent.Pos, area, 0x1F); unsigned long before = g_searchID;
        CHECK(Function(g_self, 0, g_type) == want); After(1, before); CHECK(!memcmp(&g_area, &area, sizeof area));
    }
    ClearMaps(); g_count = 0; Put(0x0F, 9, 9, 3); Thing* far_one = Put(0x1F, 12, 9, 3); Put(0x1E, 9, 9, 3); Put(7, 9, 9, 3);      // the nearer ones are not AI creatures
    Parent(9, 9, 6); for (n = 0; n < 4; ++n) g_answer[n] = 7; for (n = 0; n < 3; ++n) g_asked[n] = 0; CHECK(Function(g_self, 0, g_type) == far_one); for (n = 0; n < 3; ++n) CHECK(g_asked[n] == 1);
    printf(g_fails ? "007f68b0_TEST FAIL\n" : "007f68b0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
