// the thing maps that CThingSearchTools searches: two maps, each with three layers of cells (1, 2 and 8 units wide); a cell holds a list of entries; an entry can stand in several cells and is looked at once in a search
struct Box { int X0, Y0, X1, Y1; }; struct Entry { int Base; void* Of; char Gap[0x44]; unsigned int Seen; }; struct Node { Entry* Item; Node* Next; }; struct Size { int A, Width, B, C, D; }; struct Grid { Node** Cell; int A, B; }; struct Map { void* Table; Size* Sizes; int Gap[3]; Grid* Grids; int Left, Top; };
struct Layer { int Cells, Shift, A, B; }; extern "C" { unsigned int g_lookups, g_scanned, g_search; int g_layers = 3; Layer g_layer[3] = { { 0, 0 }, { 0, 1 }, { 0, 3 } }; }
//A 013b89a8 _g_lookups
//A 013b89ac _g_scanned
//A 013b89b0 _g_search
//A 013ba848 _g_layers
//A 0137dad8 _g_layer
enum { SIDE = 16, THINGS = 12 }; struct Tools { int Base[3]; Vec Found; }; static Tools g_tools; static const Box* g_box; static Map g_map[2]; static int g_maps; static Size g_size[2][3]; static Grid g_grid[2][3]; static Node* g_cell[2][3][SIDE * SIDE]; static Entry g_entry[THINGS]; static Node g_node[200]; static int g_nodes;
extern "C" void __fastcall MapsInArea(void* self, void*, const Box* box, Vec* to) { CHECK(self == &g_tools && box == g_box && to == &g_tools.Found && to->First == to->Last); static Map* list[2]; list[0] = &g_map[0]; list[1] = &g_map[1]; to->First = (char*)list; to->Last = to->End = (char*)(list + g_maps); }
extern "C" Box* __fastcall LocalArea(void* self, void*, Box* result, const Map* map, const Box* box) { CHECK(self == &g_tools && box == g_box); Box b = { box->X0 - map->Left, box->Y0 - map->Top, box->X1 - map->Left, box->Y1 - map->Top }; if (b.X0 < 0) b.X0 = 0; if (b.Y0 < 0) b.Y0 = 0; if (b.X1 > SIDE) b.X1 = SIDE; if (b.Y1 > SIDE) b.Y1 = SIDE; if (b.X1 <= b.X0 || b.Y1 <= b.Y0) b.X0 = b.Y0 = b.X1 = b.Y1 = 0; *result = b; return result; }
//A 0049c6f0 MapsInArea 16
//A 0049c700 LocalArea 20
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
