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
