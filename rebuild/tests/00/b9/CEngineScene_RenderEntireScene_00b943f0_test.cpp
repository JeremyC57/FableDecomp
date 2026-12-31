// Links the row's object: CEngineScene::RenderEntireScene(layer). No current cell; when the grid holds the layer, the top level of every part of every map draws all of its cell 0, 0 in order; then the first list of moving primitives: one of the layer is
// drawn by the manager of its type (table entry 7, with an empty chain), marked with the current frame when that answers 2, and the next primitive follows; one of another layer is skipped by its other link.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Node { unsigned long Colour; Node *Parent, *Left, *Right; long Key; union { Node* Head; void* Data; long Stats[7]; } V; };          // an STLport tree node; the head is its own node
struct Tree { Node* Head; unsigned long Count; };
static Node* Link(Node* nodes, int low, int high, Node* parent) { if (low >= high) return 0; int m = (low + high) / 2; Node* n = nodes + m; n->Colour = 1; n->Parent = parent; n->Left = Link(nodes, low, m, n); n->Right = Link(nodes, m + 1, high, n); return n; }
static void Build(Node* head, Node* nodes, int n) { head->Colour = 0; head->Parent = Link(nodes, 0, n, head); head->Left = n ? nodes : head; head->Right = n ? nodes + n - 1 : head; }
struct Scene { unsigned long a; Tree Maps; unsigned long b[4]; unsigned long GridLayers; void *First, *Second; unsigned long c; Tree Stats; unsigned long d[4]; unsigned long Cell; unsigned long After; };
struct Grid { int Outer, Inner; }; struct GridPointer { Grid* Object; long* Count; }; struct Map { unsigned char a[0x18]; GridPointer* Levels; };
static Scene g_scene; static Node g_outer_head, g_outer[3], g_inner_head[3], g_inner[3][5], g_stats_head, g_stats[3]; static Grid g_grids[3][5]; static GridPointer g_levels[3][5]; static Map g_maps[3][5];
static int g_outers = 0, g_seen = 0, g_lists = 0; static int g_inners[3], g_order[2][16]; static void* g_result = 0;
extern "C" void __cdecl Rebalance(Node*, Node**) { }
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=_Rebalance")
static void Seen(Grid* self) { CHECK(g_seen < 16 && g_lists == 0); g_order[0][g_seen] = self->Outer; g_order[1][g_seen++] = self->Inner; }
static void SetUp(int shape, unsigned long layers)                                       // up to 3 maps of up to 5 parts each; the statistics hold layers 1, 4 and 8
{
    int i, j; std::memset(&g_scene, 0x5A, sizeof(g_scene)); g_outers = shape % 4; g_seen = g_lists = 0; g_result = 0;
    for (i = 0; i < 3; ++i) { g_inners[i] = (shape / 4 + 2 * i) % 6; g_outer[i].Key = i; g_outer[i].V.Head = &g_inner_head[i]; for (j = 0; j < 5; ++j) { g_grids[i][j].Outer = i; g_grids[i][j].Inner = j; g_levels[i][j].Object = &g_grids[i][j]; g_maps[i][j].Levels = &g_levels[i][j]; g_inner[i][j].Key = j; g_inner[i][j].V.Data = &g_maps[i][j]; } Build(&g_inner_head[i], g_inner[i], g_inners[i]); }
    Build(&g_outer_head, g_outer, g_outers); g_scene.Maps.Head = &g_outer_head; g_scene.Maps.Count = g_outers; g_scene.GridLayers = layers; g_scene.First = &g_grids[0][0]; g_scene.Second = &g_grids[1][1];
    for (i = 0; i < 3; ++i) { g_stats[i].Key = i ? 2 << i : 1; for (j = 0; j < 7; ++j) g_stats[i].V.Stats[j] = 10 * i + j + 1; } Build(&g_stats_head, g_stats, 3); g_scene.Stats.Head = &g_stats_head; g_scene.Stats.Count = 3;
}
static void Look(bool cells, unsigned long layer)                                      // every part once in order, and the statistics of the layer: found, or new with zeros
{
    int i, j, k = 0; if (cells) for (i = 0; i < g_outers; ++i) for (j = 0; j < g_inners[i]; ++j, ++k) CHECK(k < g_seen && g_order[0][k] == i && g_order[1][k] == j); CHECK(g_seen == k);
    int at = layer == 1 ? 0 : layer == 4 ? 1 : layer == 8 ? 2 : -1; for (i = 0; i < 3; ++i) for (j = 0; j < 7; ++j) CHECK(g_stats[i].V.Stats[j] == 10 * i + j + 1);
    if (at >= 0) CHECK((g_result == 0 || g_result == g_stats[at].V.Stats) && g_scene.Stats.Count == 3);
    else { Node* n = g_stats_head.Parent; while (n && n->Key != (long)layer) n = (unsigned long)n->Key < layer ? n->Right : n->Left; CHECK(n != 0 && g_scene.Stats.Count == 4); if (n) { CHECK(g_result == 0 || g_result == n->V.Stats); for (j = 0; j < 7; ++j) CHECK(n->V.Stats[j] == 0); CHECK(n->Left == 0 && n->Right == 0); std::free(n); } }
}
static void Result(void* stats) { if (g_result == 0) g_result = stats; CHECK(stats == g_result && stats != 0); }
static unsigned long g_layer = 0; extern "C" { unsigned short Frame = 0x1234; struct Manager; struct TypeInfo { unsigned long a[4]; Manager* Managers[8]; }; TypeInfo* Types = 0; }
struct Manager { void* const* Table; }; struct Primitive { unsigned long a[2]; long Type; unsigned long b[9]; unsigned long Layers; unsigned short c, Drawn; Primitive* Next; unsigned long d; Primitive* NextOther; unsigned long After; };
static Manager g_managers[4]; static TypeInfo g_types; static Primitive g_prims[6]; static int g_drawn[8], g_draws = 0;
extern "C" void __fastcall Cell(Grid* self, int, unsigned long x, unsigned long y, unsigned long layer, void* stats) { Seen(self); Result(stats); CHECK(x == 0 && y == 0 && layer == g_layer && g_scene.Cell == 0xFFFFFFFF && g_draws == 0); }
static void __fastcall Wrong(void*, int) { CHECK(!"table entry"); }
static long __fastcall Draw(Manager* self, int, Primitive* item, unsigned long layer, const unsigned long* chain) { CHECK(layer == g_layer && self == &g_managers[item->Type] && chain[0] == 0 && chain[1] == 0 && g_draws < 8); g_drawn[g_draws++] = (int)(item - g_prims); return (item - g_prims) % 4; }
static void* const g_table[8] = { (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)Draw };
extern "C" void __fastcall Row(Scene* self, int, unsigned long layer);
#pragma comment(linker, "/alternatename:@Row@12=?RenderEntireScene@CEngineScene@@QAEXW4EEngineRenderLayer@@@Z")
#pragma comment(linker, "/alternatename:?RenderCellAll@CEngineSceneGrid@@QAEXKKW4EEngineRenderLayer@@AAVCEngineSceneRenderStats@@@Z=@Cell@24")
#pragma comment(linker, "/alternatename:?CurrentRenderFrame@CEngineInternalPrimitiveBase@@0GA=_Frame")
#pragma comment(linker, "/alternatename:?GPPrimitiveTypeInfo@NEngineInternal@@3PAVCEnginePrimitiveTypeInfo@@A=_Types")
int main()
{
    int shape, n, i, k; Types = &g_types; for (i = 0; i < 4; ++i) { g_managers[i].Table = g_table; g_types.Managers[i] = &g_managers[i]; }
    for (shape = 0; shape < 24; ++shape) for (g_layer = 1; g_layer < 32; g_layer *= 2) for (n = 0; n < 7; ++n) {
        unsigned long layers = shape & 1 ? 0xD : 0x12; SetUp(shape, layers); g_draws = 0; g_scene.First = n ? g_prims : 0; std::memset(g_prims, 0x5A, sizeof(g_prims));
        for (i = 0; i < 6; ++i) { g_prims[i].Type = (i + shape) % 4; g_prims[i].Layers = (0x35 >> i) * 3 + i; g_prims[i].Next = i + 1 < n ? &g_prims[i + 1] : 0; g_prims[i].NextOther = i + 2 < n ? &g_prims[i + 2] : 0; }
        Row(&g_scene, 0, g_layer); Look((layers & g_layer) != 0, g_layer); CHECK(g_scene.Cell == 0xFFFFFFFF && g_scene.After == 0x5A5A5A5A && g_scene.Second == &g_grids[1][1]); bool drawn[6]; for (i = 0; i < 6; ++i) drawn[i] = false;
        for (i = k = 0; i < n;) { if (g_prims[i].Layers & g_layer) { CHECK(k < g_draws && g_drawn[k] == i); ++k; drawn[i] = i % 4 == 2; ++i; } else i += 2; } CHECK(k == g_draws); for (i = 0; i < 6; ++i) CHECK(g_prims[i].Drawn == (drawn[i] ? 0x1234 : 0x5A5A) && g_prims[i].c == 0x5A5A);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00b943f0_TEST PASS\n");
    return 0;
}
