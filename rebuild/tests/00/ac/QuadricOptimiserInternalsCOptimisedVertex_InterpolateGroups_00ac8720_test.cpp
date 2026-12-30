// Links the row's object: QuadricOptimiserInternals::COptimisedVertex::InterpolateGroups(other, t). Every weight of the vertex becomes weight * (1 - t); every group of the other vertex adds its weight * t, a group that is not there comes with
// that weight; the other vertex stays. _Rb_global::_Rebalance is bound here (it leaves the tree as it is).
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
extern "C" void __fastcall Row(Vertex* self, int, const Vertex* other, float t);
#pragma comment(linker, "/alternatename:@Row@16=?InterpolateGroups@COptimisedVertex@QuadricOptimiserInternals@@QAEXABV12@M@Z")
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=_Rebalance")
int main()
{
    static const unsigned long keys[7] = { 40, 0x80000010, 20, 60, 10, 30, 50 }; static const float ts[4] = { 0.0f, 0.25f, 0.5f, 1.0f }; int a, b, i, k, m, j;
    for (a = 0; a < 128; a += 3) for (b = 0; b < 128; b += 5) for (i = 0; i < 4; ++i) {
        NewHeap(); std::memset(&g_a, 0x5A, sizeof(g_a)); std::memset(&g_b, 0x5A, sizeof(g_b)); g_a.Groups = NewTree(); g_b.Groups = NewTree(); float want[7]; Pair before[8], got[8]; int both = 0;
        for (k = 0; k < 7; ++k) { want[k] = 0; if (a >> k & 1) { Add(g_a.Groups, keys[k], k + 1.0f); want[k] = (k + 1.0f) * (1 - ts[i]); } if (b >> k & 1) { Add(g_b.Groups, keys[k], 8.0f * k + 4.0f); want[k] += (8.0f * k + 4.0f) * ts[i]; } if ((a | b) >> k & 1) ++both; }
        m = Read(g_b.Groups, before); Row(&g_a, 0, &g_b, ts[i]); CHECK(Read(g_b.Groups, got) == m && std::memcmp(before, got, m * sizeof(Pair)) == 0);
        CHECK(Read(g_a.Groups, got) == both); for (j = 0; j < both; ++j) { for (k = 0; k < 7 && keys[k] != got[j].Key; ++k) ; CHECK(k < 7 && ((a | b) >> k & 1) && got[j].Value == want[k]); if (j) CHECK(got[j - 1].Key < got[j].Key); }
        CHECK(g_wrong == 0 && Live() == 2 + both + m); for (k = 0; k < 0x9C; ++k) CHECK(g_a.Before[k] == 0x5A); for (k = 0; k < 0x10; ++k) CHECK(g_a.After[k] == 0x5A);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00ac8720_TEST PASS\n");
    return 0;
}
