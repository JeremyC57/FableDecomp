// Links the row's object: QuadricOptimiserInternals::COptimisedVertex::RemapGroups(remap). When no group of the vertex is in the table nothing happens; else a new map is built (a group in the table gets its new number, weights of the same number
// are added up) and assigned to the vertex's map, and the new map is given up again. The assignment and _Rb_global::_Rebalance are bound here.
// malloc and free of this program: every block is written down, a wrong free is counted
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[8192]; static int g_count = 0, g_wrong = 0; static double g_room[65536], g_first[65536]; static size_t g_used = 0, g_first_used = 0; static bool g_on = false;
extern "C" void* __cdecl malloc(size_t size)
{
    if (!g_on) { char* p = (char*)g_first + g_first_used; g_first_used += (size + 15) & ~15u; return p; }   // the C library's own, before the first NewHeap
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; if (!p || !g_on) return; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; std::memset(p, 0xDD, g_blocks[i].size); return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static size_t SizeOf(const void* p) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size; return 0; }
static void NewHeap() { if (!g_on) std::setvbuf(stdout, 0, _IONBF, 0); g_on = true; g_count = g_wrong = 0; g_used = 0; }
struct Node { long Color; Node *Parent, *Left, *Right; unsigned long Key; float Value; };       // one tree node, 0x18 bytes; the header's Parent is the root, Left the first node, Right the last
struct Tree { Node* Header; unsigned long Count, Compare; };
static Tree NewTree() { Tree t; t.Header = (Node*)malloc(0x18); t.Header->Color = 0; t.Header->Parent = 0; t.Header->Left = t.Header->Right = t.Header; t.Count = 0; t.Compare = 0; return t; }
static void Add(Tree& t, unsigned long key, float value)
{
    Node *at = t.Header, *n = at->Parent; bool left = true; while (n) { at = n; left = key < n->Key; n = left ? n->Left : n->Right; }
    n = (Node*)malloc(0x18); n->Color = 1; n->Parent = at; n->Left = n->Right = 0; n->Key = key; n->Value = value; ++t.Count;
    if (at == t.Header) { at->Parent = at->Left = at->Right = n; } else if (left) { at->Left = n; if (at == t.Header->Left) t.Header->Left = n; } else { at->Right = n; if (at == t.Header->Right) t.Header->Right = n; }
}
struct Pair { unsigned long Key; float Value; };
static int Walk(const Node* n, const Node* parent, Pair* out, int k) { if (!n) return k; CHECK(n->Parent == parent); k = Walk(n->Left, n, out, k); out[k].Key = n->Key; out[k].Value = n->Value; return Walk(n->Right, n, out, k + 1); }
static int Read(const Tree& t, Pair* out) { int k = Walk(t.Header->Parent, t.Header, out, 0); CHECK(k == (int)t.Count); return k; }
extern "C" void __cdecl Rebalance(Node*, Node**) {}                                   // the shape of the tree does not matter here
struct Vertex { unsigned char Before[0x9C]; Tree Groups; unsigned char After[0x10]; }; static Vertex g_a, g_b;
static int g_assigned = 0, g_n = 0; static Pair g_new[8];
extern "C" Tree* __fastcall Assign(Tree* self, int, const Tree* other) { ++g_assigned; CHECK(self == &g_a.Groups); g_n = Read(*other, g_new); return self; }
extern "C" void __fastcall Row(Vertex* self, int, const Tree* remap);
#pragma comment(linker, "/alternatename:@Row@12=?RemapGroups@COptimisedVertex@QuadricOptimiserInternals@@QAEXABV?$map@KKU?$less@K@std@@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@@Z")
#pragma comment(linker, "/alternatename:??4?$_Rb_tree@KU?$pair@$$CBKM@std@@U?$_Select1st@U?$pair@$$CBKM@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKM@std@@@2@@std@@QAEAAV01@ABV01@@Z=@Assign@12")
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=_Rebalance")
union Number { unsigned long Key; float AsFloat; };
int main()
{
    static const unsigned long keys[6] = { 40, 0x80000010, 20, 60, 10, 30 }, from[5] = { 20, 60, 0x80000010, 7, 30 }, to[5] = { 40, 5, 10, 40, 5 }; int a, b, i, k, j;      // 7 is no group of the vertex
    for (a = 0; a < 64; ++a) for (b = 0; b < 32; ++b) {
        NewHeap(); std::memset(&g_a, 0x5A, sizeof(g_a)); g_a.Groups = NewTree(); Tree remap = NewTree(); Pair before[8], after[8]; g_assigned = g_n = 0; bool any = false; Pair want[8]; int n = 0;
        for (i = 0; i < 5; ++i) if (b >> i & 1) { Number x; x.Key = to[i]; Add(remap, from[i], x.AsFloat); }
        for (k = 0; k < 6; ++k) if (a >> k & 1) {
            unsigned long key = keys[k]; Add(g_a.Groups, key, k + 0.5f); for (i = 0; i < 5; ++i) if ((b >> i & 1) && from[i] == key) { any = true; key = to[i]; break; }
            for (j = 0; j < n && want[j].Key != key; ++j) ; if (j == n) { want[n].Key = key; want[n++].Value = 0; } want[j].Value += k + 0.5f;
        }
        int m = Read(g_a.Groups, before), live = Live(); Row(&g_a, 0, &remap); CHECK(Read(g_a.Groups, after) == m && std::memcmp(before, after, m * sizeof(Pair)) == 0); CHECK(g_wrong == 0 && Live() == live);
        CHECK(g_assigned == any); if (any) { CHECK(g_n == n); for (i = 0; i < g_n; ++i) { for (j = 0; j < n && want[j].Key != g_new[i].Key; ++j) ; CHECK(j < n && want[j].Value == g_new[i].Value); if (i) CHECK(g_new[i - 1].Key < g_new[i].Key); } }
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00ac97d0_TEST PASS\n");
    return 0;
}
