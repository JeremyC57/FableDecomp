// Behaviour test for 0x0050A650, CWorldMap::GetMapNavigationAreaInit: the three searches for creature generators, navigation seeds and region exits of the quest in an area, and the growth of its lists of boxes and navigation positions. Runs the row's object.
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
// the growth of a vector of values of W words, called by itself: room for twice the size (or size + n), the old block freed once, the order kept; n values, the value may stand in the old block
template<int W> struct Words { int At[W]; };
template<int W> static void GrowthOf(void (__fastcall *grow)(Vec*, void*, void*, const void*, const void*, unsigned int, bool))
{
    typedef Words<W> T; for (int turn = 0; turn < 3000; ++turn) {
        int size = Random(9), at = Random(size + 1), n = Random(5), i, k, len = size + (size > n ? size : n); T key[16], other; bool end = at == size && Random(2); FreshHeap(); T* c = size || Random(2) ? (T*)malloc(sizeof(T) * (size + Random(2))) : 0;
        for (k = 0; k < W; ++k) { other.At[k] = Random(100000); for (i = 0; i < size; ++i) c[i].At[k] = key[i].At[k] = Random(100000); } const T* x = &other; if (size && Random(3) == 0) x = c + Random(size); T value = *x; Vec v = { (char*)c, (char*)(c + size), (char*)(c + size) };
        int before = g_frees; grow(&v, 0, c + at, x, 0, n, end); T* d = (T*)v.First; for (i = size - 1; i >= at; --i) key[i + n] = key[i]; for (i = at; i < at + n; ++i) key[i] = value; size += n;
        CHECK(g_frees == before + (c != 0) && (!c || d != c) && v.Last == (char*)(d + size) && v.End == (char*)(d + len) && SizeOf(d) == sizeof(T) * len && (!d || EndIsClean(d))); if (v.Last == (char*)(d + size) && d) CHECK(!memcmp(d, key, sizeof(T) * size)); free(d); HeapIsEmpty(); if (g_fails > 10) return;
    }
}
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
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:??RCThingFilter_HasTC@@QBE_NABVCThing@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:??RCThingFilter_InArea@@QBE_NABVCThing@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetBoundingInfo@CTCPhysicsBase@@QBEXAAVC3DVector@@AAM@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetMapNavigationAreaUpdateInfo@CWorldMap@@QBEXJABVC2DBoxI@@ABVCCharString@@AAVCNavigationAreaUpdate@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetNavigationLayerAt@CWorldMap@@QBEJABVC3DVector@@PBVCThing@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?PeekClassList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?PeekTypeList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@J@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:_abort=_NeverCalled")
#pragma comment(linker, "/alternatename:_puts=_NeverCalled")
struct Entry2 { int Kind; void* Part; }; struct Extra { void** Table; int Kind; }; struct Thing { char Head[0x24]; unsigned int Parts; char Gap[0x1C]; Vec Map; char Gap2[0xC]; Extra* More; };
static Thing g_things[THINGS]; static Entry2 g_map_of[THINGS][7]; static Extra g_extra[THINGS]; static bool g_in_quest[THINGS]; static char g_filter[4], g_part[THINGS];
extern "C" int __fastcall InQuest(const void* filter, void*, const Thing* t) { CHECK(filter == g_filter); return g_in_quest[t - g_things] | 0x4400; }
#pragma comment(linker, "/alternatename:??RCThingFilter_IsInQuestOrNullQuest@@QBE_NABVCThing@@@Z=@InQuest@12")
static int __fastcall IsKind(Extra* self, void*, int kind) { return (self->Kind == kind) | 0x4400; } static void* g_table[30];
typedef void __fastcall SearchCall(const void* tools, void*, const Box* area, const void* filter, Vec* out); extern "C" SearchCall Generators, Seeds, Exits;
#pragma comment(linker, "/alternatename:@Generators@20=??$GetAllTCsInRoughArea@VCTCCreatureGenerator@@VCThingFilter_IsInQuestOrNullQuest@@V?$vector@PBVCTCCreatureGenerator@@V?$allocator@PBVCTCCreatureGenerator@@@std@@@std@@@CThingSearchTools@@QBEXABVC2DBoxI@@ABVCThingFilter_IsInQuestOrNullQuest@@AAV?$vector@PBVCTCCreatureGenerator@@V?$allocator@PBVCTCCreatureGenerator@@@std@@@std@@@Z")
#pragma comment(linker, "/alternatename:@Seeds@20=??$GetAllTCDsInRoughArea@VCTCDNavigationSeed@@VCThingFilter_IsInQuestOrNullQuest@@V?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@@CThingSearchTools@@QBEXABVC2DBoxI@@ABVCThingFilter_IsInQuestOrNullQuest@@AAV?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@@Z")
#pragma comment(linker, "/alternatename:@Exits@20=??$GetAllTCDsInRoughArea@VCTCDRegionExit@@VCThingFilter_IsInQuestOrNullQuest@@V?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@@CThingSearchTools@@QBEXABVC2DBoxI@@ABVCThingFilter_IsInQuestOrNullQuest@@AAV?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@@Z")
extern "C" void __fastcall GrowBoxes(Vec*, void*, void*, const void*, const void*, unsigned int, bool); extern "C" void __fastcall GrowPositions(Vec*, void*, void*, const void*, const void*, unsigned int, bool);
#pragma comment(linker, "/alternatename:@GrowBoxes@28=?_M_insert_overflow@?$vector@VC2DBoxF@@V?$allocator@VC2DBoxF@@@std@@@std@@IAEXPAVC2DBoxF@@ABV3@ABU__false_type@2@I_N@Z")
#pragma comment(linker, "/alternatename:@GrowPositions@28=?_M_insert_overflow@?$vector@VCNavigationPosition@@V?$allocator@VCNavigationPosition@@@std@@@std@@IAEXPAVCNavigationPosition@@ABV3@ABU__false_type@2@I_N@Z")
// the helpers of the two growths by themselves: free functions with their first two values in registers (the caller's stack is left clean by them)
struct Four { int At[4]; }; struct Three { int At[3]; }; extern "C" Four* __fastcall CopyBoxes(const Four* first, const Four* last, Four* to, const void* tag); extern "C" Four* __fastcall FillBoxes(Four* to, unsigned int n, const Four* x, const void* tag); extern "C" Three* __fastcall CopyPositions(const Three* first, const Three* last, Three* to, const void* tag);
#pragma comment(linker, "/alternatename:@CopyBoxes@16=??$__uninitialized_copy@PAVC2DBoxF@@PAV1@@std@@YIPAVC2DBoxF@@PAV1@00ABU__false_type@0@@Z")
#pragma comment(linker, "/alternatename:@FillBoxes@16=??$__uninitialized_fill_n@PAVC2DBoxF@@IV1@@std@@YIPAVC2DBoxF@@PAV1@IABV1@ABU__false_type@0@@Z")
#pragma comment(linker, "/alternatename:@CopyPositions@16=??$__uninitialized_copy@PAVCNavigationPosition@@PAV1@@std@@YIPAVCNavigationPosition@@PAV1@00ABU__false_type@0@@Z")
static void Helpers() { Four a[9], b[10], c[10]; Three p[9], q[10]; for (int turn = 0; turn < 500; ++turn) { int n = Random(10), i; for (i = 0; i < 36; ++i) a[0].At[i] = Random(99999); for (i = 0; i < 27; ++i) p[0].At[i] = Random(99999); memset(b, 7, sizeof b); memset(c, 7, sizeof c); memset(q, 7, sizeof q);
    CHECK(CopyBoxes(a, a + n, b, 0) == b + n && !memcmp(a, b, 16 * n) && b[n].At[0] == 0x07070707); CHECK(FillBoxes(c, n, a + 3, 0) == c + n && c[n].At[0] == 0x07070707); for (i = 0; i < n; ++i) CHECK(!memcmp(c + i, a + 3, 16)); CHECK(CopyPositions(p, p + n, q, 0) == q + n && !memcmp(p, q, 12 * n) && q[n].At[0] == 0x07070707); } }
int main()
{
    Helpers(); CHECK(sizeof(Thing) == 0x60 && &((Thing*)0)->Map == (Vec*)0x44); GrowthOf<4>(GrowBoxes); GrowthOf<3>(GrowPositions); g_table[28] = (void*)IsKind; int all = 0; static SearchCall* const calls[3] = { Generators, Seeds, Exits };
    for (int turn = 0; turn < 9000; ++turn) {
        int which = turn % 3, i, k; bool want[THINGS];
        for (i = 0; i < THINGS; ++i) {        // the parts of a thing stand in the order of their kinds; a generator is kind 0x3D
            bool has = Random(3) != 0; int n = 0; Entry2* e = g_map_of[i]; for (k = Random(4); k--;) { e[n].Kind = (n ? e[n - 1].Kind : 0) + 1 + Random(15); e[n++].Part = 0; } if (has) { e[n].Kind = 0x3D; e[n++].Part = &g_part[i]; } for (k = Random(3); k--;) { e[n].Kind = (n && e[n - 1].Kind > 0x3D ? e[n - 1].Kind : 0x3D) + 1 + Random(20); e[n++].Part = 0; }
            g_things[i].Parts = ~0x20000000u | (has ? 0x20000000u : 0); g_things[i].Map.First = (char*)e; g_things[i].Map.Last = (char*)(e + n); g_extra[i].Table = g_table; g_extra[i].Kind = Random(3) ? which == 1 ? 0x15 : 0x19 : 0x15 + Random(6); g_things[i].More = Random(4) ? &g_extra[i] : 0; g_in_quest[i] = Random(4) != 0;
            want[i] = g_in_quest[i] && (which == 0 ? has : g_things[i].More && g_extra[i].Kind == (which == 1 ? 0x15 : 0x19)); }
        NewMaps((char*)g_things, sizeof(Thing)); Box b = NewBox(); g_box = &b; int order[THINGS], n = Search(&b, order), m = 0; unsigned int search = g_search, lookups = g_lookups; FreshHeap(); Vec v = { 0, 0, 0 }; int old = Random(3); if (old) { v.First = (char*)malloc(4 * old); v.Last = v.End = v.First + 4 * old; for (i = 0; i < old; ++i) ((int*)v.First)[i] = 77 + i; }
        calls[which](&g_tools, 0, &b, g_filter, &v); int got = (v.Last - v.First) / 4; void** d = (void**)v.First; for (i = 0; i < old; ++i) CHECK(d[i] == (void*)(77 + i));
        for (k = 0; k < n; ++k) if (want[order[k]]) { CHECK(old + m < got && d[old + m] == (which ? (void*)&g_things[order[k]] : (void*)&g_part[order[k]])); ++m; } CHECK(old + m == got && g_search == search + 1 && g_lookups == lookups + 1 && g_scanned == 0 && g_tools.Found.Last == g_tools.Found.First); all += m; free(d); HeapIsEmpty(); if (g_fails > 10) break;
    }
    CHECK(all > 4000);
    printf(g_fails ? "0050a650_TEST FAIL\n" : "0050a650_TEST PASS\n");
    return g_fails ? 1 : 0;
}
