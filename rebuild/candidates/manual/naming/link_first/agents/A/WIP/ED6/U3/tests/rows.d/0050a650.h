//T CWorldMap::GetMapNavigationAreaInit: the three searches for creature generators, navigation seeds and region exits of the quest in an area, and the growth of its lists of boxes and navigation positions
//P heap growwords maps
struct Entry2 { int Kind; void* Part; }; struct Extra { void** Table; int Kind; }; struct Thing { char Head[0x24]; unsigned int Parts; char Gap[0x1C]; Vec Map; char Gap2[0xC]; Extra* More; };
static Thing g_things[THINGS]; static Entry2 g_map_of[THINGS][7]; static Extra g_extra[THINGS]; static bool g_in_quest[THINGS]; static char g_filter[4], g_part[THINGS];
extern "C" int __fastcall InQuest(const void* filter, void*, const Thing* t) { CHECK(filter == g_filter); return g_in_quest[t - g_things] | 0x4400; }
//A 006a7c60 InQuest 12
static int __fastcall IsKind(Extra* self, void*, int kind) { return (self->Kind == kind) | 0x4400; } static void* g_table[30];
typedef void __fastcall SearchCall(const void* tools, void*, const Box* area, const void* filter, Vec* out); extern "C" SearchCall Generators, Seeds, Exits;
//X 00518340 Generators 20
//X 005185f0 Seeds 20
//X 00518900 Exits 20
extern "C" void __fastcall GrowBoxes(Vec*, void*, void*, const void*, const void*, unsigned int, bool); extern "C" void __fastcall GrowPositions(Vec*, void*, void*, const void*, const void*, unsigned int, bool);
//X 00517cb0 GrowBoxes 28
//X 00517ba0 GrowPositions 28
// the helpers of the two growths by themselves: free functions with their first two values in registers (the caller's stack is left clean by them)
struct Four { int At[4]; }; struct Three { int At[3]; }; extern "C" Four* __fastcall CopyBoxes(const Four* first, const Four* last, Four* to, const void* tag); extern "C" Four* __fastcall FillBoxes(Four* to, unsigned int n, const Four* x, const void* tag); extern "C" Three* __fastcall CopyPositions(const Three* first, const Three* last, Three* to, const void* tag);
//X 0050d600 CopyBoxes 16
//X 0050d640 FillBoxes 16
//X 00510fe0 CopyPositions 16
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
