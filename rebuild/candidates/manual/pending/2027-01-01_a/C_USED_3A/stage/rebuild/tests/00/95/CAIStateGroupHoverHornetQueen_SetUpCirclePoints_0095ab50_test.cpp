// Behaviour test for 0x0095AB50, CAIStateGroup_HoverHornetQueen::SetUpCirclePoints finds its markers with CThingSearchTools::GetPFirstThingInRoughArea<CThing>: the first thing of the area with the script name, each looked at once; false and nothing written without one. Runs the row's object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
void* __cdecl operator new(unsigned int size) { return malloc(size); }
void __cdecl operator delete(void* p) { free(p); }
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
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?PeekThingSearchTools@CAIStateGroupBase@@IBEABVCThingSearchTools@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@IAEXPAV?$CIntelligentPointer@VCThing@@@@ABV3@ABU__false_type@2@I_N@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?erase@?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEPAV?$CIntelligentPointer@VCThing@@@@PAV3@0@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?g_HornetDiveBombRange@@3MA=_NeverCalled")
#pragma comment(linker, "/alternatename:@__security_check_cookie@4=_NeverCalled")
#pragma comment(linker, "/alternatename:_sprintf=_NeverCalled")
static int g_things[THINGS], g_calls; static char g_filter[4];
extern "C" int __fastcall HasName(const void* filter, void*, const int* thing) { CHECK(filter == g_filter && thing >= g_things && thing < g_things + THINGS); ++g_calls; return *thing | 0x3300; }
#pragma comment(linker, "/alternatename:??RCThingFilter_HasScriptName@@QBE_NABVCThing@@@Z=@HasName@12")
extern "C" int __fastcall First(const void* tools, void*, const Box* area, const void* filter, int** out);
#pragma comment(linker, "/alternatename:@First@20=??$GetPFirstThingInRoughArea@VCThingFilter_HasScriptName@@VCThing@@@CThingSearchTools@@QBE_NABVC2DBoxI@@ABVCThingFilter_HasScriptName@@PAPAVCThing@@@Z")
int main()
{
    int found = 0, none = 0;
    for (int turn = 0; turn < 6000; ++turn) {
        for (int i = 0; i < THINGS; ++i) g_things[i] = Random(4) == 0; NewMaps((char*)g_things, sizeof(int)); Box b = NewBox(); g_box = &b; int order[THINGS], n = Search(&b, order), k = 0; unsigned int search = g_search, lookups = g_lookups; g_calls = 0; while (k < n && !g_things[order[k]]) ++k;
        int mark, *out = &mark, got = First(&g_tools, 0, &b, g_filter, &out) & 0xFF; CHECK(got == (k < n) && out == (k < n ? &g_things[order[k]] : &mark) && g_calls == (k < n ? k + 1 : n) && g_search == search + 1 && g_lookups == lookups + 1 && g_scanned == 0 && (got || g_tools.Found.Last == g_tools.Found.First)); if (got) ++found; else ++none; if (g_fails > 10) break;
    }
    CHECK(found > 1000 && none > 1000);
    printf(g_fails ? "0095ab50_TEST FAIL\n" : "0095ab50_TEST PASS\n");
    return g_fails ? 1 : 0;
}
