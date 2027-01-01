// Behaviour test for 0x004FF920, CWorldMap::Update sets the things near the camera moving through CThingSearchTools::ForEachInRoughArea<CThingPhysical>: every live thing of the area once, in the order of the cells; true if one call said so. Runs the text of the row's file: it stands in this file, because it uses names of an unnamed namespace, which no other file can define.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/compiled/00/4f/CWorldMap_Update_004ff920.cpp"
void* __cdecl operator new(unsigned int size) { return malloc(size); }
void __cdecl operator delete(void* p) { free(p); }
namespace { bool __fastcall CThingPhysical_SetAsMoving(CThingPhysical&) { exit(2); return false; } }       // no path of this test reaches it
namespace BehaviourTest {
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(const void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
static char g_heap[0x40000]; static unsigned int g_top; static int g_on, g_mallocs, g_frees, g_refuse;      // the heap of the function: every block filled, every block given back once; g_refuse: how many requests go through before one is refused (-1: none)
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on && g_refuse >= 0 && g_refuse-- == 0) return 0; char* p = g_heap + g_top + 8; g_top += (size + 23) & ~7u; if (g_top > sizeof g_heap) exit(3); *(unsigned int*)(p - 8) = 0x600D; *(unsigned int*)(p - 4) = size; memset(p, 0x5B, size + 8); if (g_on) ++g_mallocs; return p; }
extern "C" void __cdecl free(void* p) { if (!g_on || !p) return; CHECK(((unsigned int*)p)[-2] == 0x600D); ((unsigned int*)p)[-2] = 0xDEAD; ++g_frees; }
static unsigned int SizeOf(const void* p) { return p && ((unsigned int*)p)[-2] == 0x600D ? ((unsigned int*)p)[-1] : 0; }      // the size of a block that is in use
static bool EndIsClean(const void* p) { return At<unsigned int>(p, SizeOf(p)) == 0x5B5B5B5B; }
static unsigned int g_bottom; static void FreshHeap() { if (!g_bottom) g_bottom = g_top + 0x4000; g_top = g_bottom; g_mallocs = g_frees = 0; g_refuse = -1; g_on = 1; }
static void HeapIsEmpty() { g_on = 0; CHECK(g_mallocs == g_frees); }
struct Vec { char* First; char* Last; char* End; };
// the thing maps that CThingSearchTools searches: two maps, each with three layers of cells (1, 2 and 8 units wide); a cell holds a list of entries; an entry can stand in several cells and is looked at once in a search
struct Box { int X0, Y0, X1, Y1; }; struct Entry { int Base; void* Of; char Gap[0x44]; unsigned int Seen; }; struct Node { Entry* Item; Node* Next; }; struct Size { int A, Width, B, C, D; }; struct Grid { Node** Cell; int A, B; }; struct Map { void* Table; Size* Sizes; int Gap[3]; Grid* Grids; int Left, Top; };
struct Layer { int Cells, Shift, A, B; }; extern "C" { unsigned int g_lookups, g_scanned, g_search; int g_layers = 3; Layer g_layer[3] = { { 0, 0 }, { 0, 1 }, { 0, 3 } }; }
#pragma comment(linker, "/alternatename:?NoLookups@CThingSearchTools@@2KA=_g_lookups")
#pragma comment(linker, "/alternatename:?NoThingsScanned@CThingSearchTools@@2KA=_g_scanned")
#pragma comment(linker, "/alternatename:?SearchID@CThingSearchTools@@2KA=_g_search")
#pragma comment(linker, "/alternatename:?MaxLayers@NThingMap@@3JA=_g_layers")
#pragma comment(linker, "/alternatename:?LayerInfo@NThingMap@@3QBVCLayerInfo@1@B=_g_layer")
enum { SIDE = 16, THINGS = 12 }; struct Tools { int Base[3]; Vec Found; }; static Tools g_tools; static const Box* g_box; static Map g_map[2]; static int g_maps; static Size g_size[2][3]; static Grid g_grid[2][3]; static Node* g_cell[2][3][SIDE * SIDE]; static Entry g_entry[THINGS]; static Node g_node[200]; static int g_nodes;
extern "C" void __fastcall MapsInArea(void* self, void*, const Box* box, Vec* to) { CHECK(self == &g_tools && box == g_box && to == &g_tools.Found && to->First == to->Last); static Map* list[2]; list[0] = &g_map[0]; list[1] = &g_map[1]; to->First = (char*)list; to->Last = to->End = (char*)(list + g_maps); }
extern "C" Box* __fastcall LocalArea(void* self, void*, Box* result, const Map* map, const Box* box) { CHECK(self == &g_tools && box == g_box); Box b = { box->X0 - map->Left, box->Y0 - map->Top, box->X1 - map->Left, box->Y1 - map->Top }; if (b.X0 < 0) b.X0 = 0; if (b.Y0 < 0) b.Y0 = 0; if (b.X1 > SIDE) b.X1 = SIDE; if (b.Y1 > SIDE) b.Y1 = SIDE; if (b.X1 <= b.X0 || b.Y1 <= b.Y0) b.X0 = b.Y0 = b.X1 = b.Y1 = 0; *result = b; return result; }
#pragma comment(linker, "/alternatename:?GetAllThingMapsInArea@CThingSearchTools@@IBEXABVC2DBoxI@@AAV?$vector@PAVCThingMap@NThingMap@@V?$allocator@PAVCThingMap@NThingMap@@@std@@@std@@@Z=@MapsInArea@16")
#pragma comment(linker, "/alternatename:?ClipAndConvertWorldMapAreaToLocalArea@CThingSearchTools@@IBE?AVC2DBoxI@@ABVCThingMap@NThingMap@@ABV2@@Z=@LocalArea@20")
static void NewMaps(char* things, int size)        // the entries of THINGS things in random cells
{
    memset(g_cell, 0, sizeof g_cell); g_nodes = 0; g_maps = Random(3); g_search = Random(1000); g_scanned = 99; memset(&g_tools, 0, sizeof g_tools);
    for (int m = 0; m < 2; ++m) { g_map[m].Sizes = g_size[m]; g_map[m].Grids = g_grid[m]; g_map[m].Left = m * SIDE; g_map[m].Top = 0; for (int l = 0; l < 3; ++l) { g_size[m][l].Width = SIDE >> g_layer[l].Shift; g_grid[m][l].Cell = g_cell[m][l]; } }
    for (int i = 0; i < THINGS; ++i) { g_entry[i].Of = things + i * size; g_entry[i].Seen = Random(g_search + 1); for (int n = 1 + Random(3); n--;) { int l = Random(3), w = SIDE >> g_layer[l].Shift; Node* d = &g_node[g_nodes++]; Node** c = &g_cell[Random(2)][l][Random(w * w)]; d->Item = &g_entry[i]; d->Next = *c; *c = d; } }
}
static int Search(const Box* box, int* order)        // which things stand in the cells that the area touches, in the order of the search
{
    int n = 0; bool seen[THINGS] = { false }; for (int m = 0; m < g_maps; ++m) { Box b; LocalArea(&g_tools, 0, &b, &g_map[m], box);
        for (int l = 0; l < 3; ++l) { int s = g_layer[l].Shift, w = SIDE >> s; for (int y = 0; y < w; ++y) for (int x = 0; x < w; ++x) if (b.X1 > b.X0 && x << s < b.X1 && (x + 1) << s > b.X0 && y << s < b.Y1 && (y + 1) << s > b.Y0) for (Node* d = g_cell[m][l][y * w + x]; d; d = d->Next) { int i = d->Item - g_entry; if (!seen[i]) { seen[i] = true; order[n++] = i; } } } }
    return n;
}
static Box NewBox() { Box b; b.X0 = Random(40) - 4; b.Y0 = Random(20) - 2; b.X1 = b.X0 + Random(20); b.Y1 = b.Y0 + Random(12); return b; }
extern "C" void __cdecl NeverCalled() { printf("a function ran that no path of this test reaches\n"); exit(2); }       // class table entries and the like: the names only have to exist
#pragma comment(linker, "/alternatename:?ShowPassabilityOverlay@CWorldMap@@QAEX_N@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?UpdateDestroyedThemeAreas@CWorldMap@@IAEXXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?g_bShowPassability@@3_NA=_NeverCalled")
struct Thing { char Head[0x6C]; unsigned char State; char Rest[3]; }; static Thing g_things[THINGS]; static int g_called[THINGS], g_calls, g_answer[THINGS];
extern "C" bool __fastcall Each(Thing* t) { int i = t - g_things; CHECK(i >= 0 && i < THINGS && g_calls < THINGS); g_called[g_calls++] = i; return g_answer[i] != 0; }
typedef bool (__fastcall *Call)(Thing*); extern "C" int __fastcall ForEach(const void* tools, void*, const Box* area, const void* filter, const Call* call);
#pragma comment(linker, "/alternatename:@ForEach@20=??$ForEachInRoughArea@VCThingPhysical@@VCThingFilter_None@@P6I_NAAV1@@Z@CThingSearchTools@@QBE_NABVC2DBoxI@@ABVCThingFilter_None@@ABQ6I_NAAVCThingPhysical@@@Z@Z")
int Run()
{
    CHECK(sizeof(Entry) == 0x50 && sizeof(Size) == 20 && sizeof(Grid) == 12); int all = 0; static const Call call = Each;
    for (int turn = 0; turn < 6000; ++turn) {
        for (int i = 0; i < THINGS; ++i) { g_things[i].State = (unsigned char)(Random(3) ? Random(256) | 3 : Random(256)); g_answer[i] = Random(8) == 0; } NewMaps((char*)g_things, sizeof(Thing)); Box b = NewBox(); g_box = &b; int order[THINGS], n = Search(&b, order), m = 0, want = 0; unsigned int search = g_search, lookups = g_lookups; g_calls = 0;
        int got = ForEach(&g_tools, 0, &b, 0, &call) & 0xFF; for (int k = 0; k < n; ++k) if ((g_things[order[k]].State & 3) == 3) { CHECK(m < g_calls && g_called[m] == order[k]); ++m; want |= g_answer[order[k]]; }
        CHECK(m == g_calls && got == want && g_search == search + 1 && g_lookups == lookups + 1 && g_scanned == 0 && g_tools.Found.Last == g_tools.Found.First); all += m; if (g_fails > 10) break;
    }
    CHECK(all > 4000);
    printf(g_fails ? "004ff920_TEST FAIL\n" : "004ff920_TEST PASS\n");
    return g_fails ? 1 : 0;
}
}
int main() { return BehaviourTest::Run(); }
