// Behaviour test for 0x00AC8A60, COptimisedPrimitive::UpdateCost, linked with the row's object: a contraction that still exists is taken out of the tree of the costs and put in again under
// its present cost, and it notes its new place; for one that does not exist nothing happens. The tree is a real one, made here; the counts of the counted pointers are read too.
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Every call the function makes is written down as text and compared with what is wanted.
static char g_log[2048];
static void Note(const char* text, ...)
{
    size_t used = strlen(g_log); if (used > sizeof g_log - 80) return;
    va_list list; va_start(list, text); _vsnprintf(g_log + used, sizeof g_log - used - 1, text, list); va_end(list);
}
static unsigned g_pool[0x8000]; static size_t g_used = 0; static int g_watch = 0;
struct Block { void* at; unsigned size; int freed; }; static Block g_blocks[64]; static int g_count = 0;     // the blocks that the function takes and gives back
extern "C" void* __cdecl malloc(size_t size)
{
    void* p = g_pool + g_used; g_used += (size + 15) / 8 * 2; if (g_used > sizeof g_pool / 4) return 0;
    memset(p, 0x5a, size + 8);                                             // eight bytes behind the block show a write past its end
    if (g_watch) { g_blocks[g_count].at = p; g_blocks[g_count].size = size; g_blocks[g_count++].freed = 0; }
    return p;
}
static void* Own(size_t size) { void* p = malloc(size); g_blocks[g_count].at = p; g_blocks[g_count].size = size; g_blocks[g_count++].freed = 0; return p; }   // a block that the test makes for the function
extern "C" void __cdecl free(void* p)
{
    if (!g_watch) return;
    for (int i = 0; i < g_count; ++i) if (g_blocks[i].at == p) { ++g_blocks[i].freed; for (int k = 0; k < 8; ++k) if (((char*)p + g_blocks[i].size)[k] != 0x5a) Note("write behind block %d; ", i); return; }
    Note("free of another place; ");
}
static bool Freed(const void* p, int times) { for (int i = 0; i < g_count; ++i) if (g_blocks[i].at == p) return g_blocks[i].freed == times; return false; }
// The tree's own balancing is left out: without it a tree is deeper, but it is in order.
struct Node { unsigned color; Node* parent; Node* left; Node* right; float cost; struct Contraction* object; struct Counter* counter; };
extern "C" void __cdecl Rebalance(Node*, Node*&) {}
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=_Rebalance")
extern "C" Node* __cdecl RebalanceForErase(Node* z, Node*& root, Node*& leftmost, Node*& rightmost)
{
    Node* head = root->parent; Node* x;
    Node* y = z->left == 0 ? z->right : z->right == 0 ? z->left : z->right;                 // what comes in z's place
    if (z->left && z->right) { for (x = z->right; x->left; x = x->left) {} x->left = z->left; z->left->parent = x; }
    if (y) y->parent = z->parent;
    if (z == root) root = y; else if (z->parent->left == z) z->parent->left = y; else z->parent->right = y;
    if (root == 0) { leftmost = rightmost = head; return z; }
    for (x = root; x->left; x = x->left) {} leftmost = x; for (x = root; x->right; x = x->right) {} rightmost = x;
    return z;
}
#pragma comment(linker, "/alternatename:?_Rebalance_for_erase@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@AAPAU32@11@Z=_RebalanceForErase")

struct Contraction { unsigned char exists; char a[0x13]; float cost; char b[0xc]; Node* place; char c[0x18]; };  // CVertexPairContraction: the cost at +0x14, its place in the tree at +0x24
struct Counter { int count; void (__fastcall* destroy)(Contraction*); Contraction* object; };                  // CCountedPointer's block
struct Pointer { Contraction* object; Counter* counter; };
static Contraction g_c[6]; static Counter* g_counter[6];
static void __fastcall Destroy(Contraction* c) { Note("destroy %d; ", (int)(c - g_c)); }
static union { double align; unsigned char bytes[0x84]; Node* words[33]; } g_primitive;                          // VertexPairContractions at +0x34: head, number; Parameters.HighPenalty at +0x7C
static void Start(const float* costs, int n)                                                                     // contractions 0 to n - 1, each held by its node only
{
    memset(&g_primitive, 0x7f, sizeof g_primitive); memset(g_c, 0x7f, sizeof g_c); g_count = 0; g_log[0] = 0;
    Node* head = (Node*)Own(sizeof(Node)); head->color = 0; head->parent = 0; head->left = head->right = head; g_primitive.words[13] = head; g_primitive.words[14] = (Node*)n;
    float penalty = 64; memcpy(g_primitive.bytes + 0x7c, &penalty, 4);
    for (int i = 0; i < n; ++i) {
        Node* x = (Node*)Own(sizeof(Node)); Node** at = &head->parent; Node* up = head; x->color = 1; x->left = x->right = 0; x->cost = costs[i]; x->object = &g_c[i];
        while (*at) { up = *at; at = costs[i] < up->cost ? &up->left : &up->right; }
        *at = x; x->parent = up; if (up == head) head->left = head->right = x; if (up == head->left && at == &up->left) head->left = x; if (up == head->right && at == &up->right) head->right = x;
        x->counter = g_counter[i] = (Counter*)Own(sizeof(Counter)); g_counter[i]->count = 1; g_counter[i]->destroy = Destroy; g_counter[i]->object = &g_c[i];
        g_c[i].exists = 1; g_c[i].cost = costs[i]; g_c[i].place = x;
    }
}
static int g_seen; static bool g_good; static char g_order[64]; static float g_last;
static void Walk(Node* x, Node* parent)
{
    if (x == 0 || ++g_seen > 20) return;
    if (x->parent != parent) g_good = false;
    Walk(x->left, x); if (x->cost < g_last) g_good = false; g_last = x->cost; sprintf(g_order + strlen(g_order), "%d:%g ", (int)(x->object - g_c), x->cost); if (x->counter != g_counter[x->object - g_c] || x->object->place != x) g_good = false; Walk(x->right, x);
}
static bool Tree(const char* want)                                                                              // the tree in order: contraction:cost
{
    Node* head = g_primitive.words[13]; Node* x; g_seen = 0; g_good = true; g_order[0] = 0; g_last = -1000; Walk(head->parent, head);
    if (head->parent == 0) { if (head->left != head || head->right != head) g_good = false; }
    else { for (x = head->parent; x->left; x = x->left) {} if (head->left != x) g_good = false; for (x = head->parent; x->right; x = x->right) {} if (head->right != x) g_good = false; }
    if (!g_good || g_seen != (int)g_primitive.words[14] || strcmp(g_order, want) != 0) { printf("tree %s number %d%s\n", g_order, (int)g_primitive.words[14], g_good ? "" : ", not in order"); return false; }
    return true;
}
static int Fail(const char* what, int n) { printf("FAIL %s %d, calls: %s\n", what, n, g_log); return 1; }
extern "C" void __fastcall Update(void* self, int, const Pointer* contraction);
#pragma comment(linker, "/alternatename:@Update@12=?UpdateCost@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXABV?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@Z")
extern "C" { unsigned long g_table[128]; }
#pragma comment(linker, "/alternatename:?GFastOneOverSqrtTable@@3PAKA=_g_table")
extern "C" { extern const float g_delta = 0.5f; }                         // the test's own limit, so that both sides of it are easy to reach
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_g_delta")
// Nothing else of the object runs here.
extern "C" void __cdecl NotReached() { printf("FAIL a function outside the test was called\n"); fflush(stdout); exit(16); }
#pragma comment(linker, "/alternatename:??0?$set@KU?$less@K@std@@V?$allocator@K@2@@std@@QAE@ABV01@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?PerformContraction@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXAAVCVertexPairContraction@2@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?DetectFoldOver@COptimisedPrimitive@QuadricOptimiserInternals@@AAE_NABVCVertexPairContraction@2@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?IsIllegal@CVertexPairContraction@QuadricOptimiserInternals@@QAE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:??1CUniqueVertex@QuadricOptimiserInternals@@QAE@XZ=_NotReached")
#pragma comment(linker, "/alternatename:?ContainsAllVertices@CVertexPairContraction@QuadricOptimiserInternals@@QAE_NABVCIndexList@2@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetRemainingVertices@COptimisedPrimitive@QuadricOptimiserInternals@@ABE?AVCIndexList@2@ABV32@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?ComputeSelfContraction@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXAAVCVertexPairContraction@2@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?Kill@COptimisedVertex@QuadricOptimiserInternals@@QAEXXZ=_NotReached")
#pragma comment(linker, "/alternatename:?ComputeVertexCost@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXAAVCOptimisedVertex@2@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?InterpolateGroups@COptimisedVertex@QuadricOptimiserInternals@@QAEXABV12@M@Z=_NotReached")
#pragma comment(linker, "/alternatename:??XCQuadric@QuadricOptimiserInternals@@QAEXN@Z=_NotReached")
#pragma comment(linker, "/alternatename:?UpdatePairContractions@COptimisedVertex@QuadricOptimiserInternals@@QAEXKAAVCOptimisedPrimitive@2@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?RemapIndex@CVertexPairContraction@QuadricOptimiserInternals@@QAEXKK@Z=_NotReached")
#pragma comment(linker, "/alternatename:?GetUnion@CIndexList@QuadricOptimiserInternals@@QBE?AV12@ABV12@@Z=_NotReached")
#pragma comment(linker, "/alternatename:?IsDegenerate@COptimisedFace@QuadricOptimiserInternals@@QBE_NXZ=_NotReached")
#pragma comment(linker, "/alternatename:?HasPairContraction@COptimisedVertex@QuadricOptimiserInternals@@QBE_NK@Z=_NotReached")

int main()
{
    static const float costs[5] = { 4, 2, 6, 8, 5 }; static const float to[7] = { 1, 5.5f, 9, 2, 4, 6, 8 };
    static const char* const want[7] = { "0:1 1:2 4:5 2:6 3:8 ", "1:2 4:5 0:5.5 2:6 3:8 ", "1:2 4:5 2:6 3:8 0:9 ", "1:2 0:2 4:5 2:6 3:8 ", "1:2 0:4 4:5 2:6 3:8 ", "1:2 4:5 2:6 0:6 3:8 ", "1:2 4:5 2:6 3:8 0:8 " };
    int i, k;
    for (i = 0; i < 7; ++i) {
        Start(costs, 5); Pointer p = { &g_c[0], g_counter[0] }; ++g_counter[0]->count; g_c[0].cost = to[i]; Node* old = g_c[0].place;
        g_watch = 1; Update(&g_primitive, 0, &p); g_watch = 0;
        if (!Tree(want[i])) return Fail("tree after a cost was changed", i);
        if (!Freed(old, 1) || g_count != 12 || !Freed(g_blocks[11].at, 0) || g_blocks[11].size != sizeof(Node) || g_c[0].place != g_blocks[11].at) return Fail("nodes", i);
        if (p.object != &g_c[0] || p.counter != g_counter[0] || g_c[0].exists != 1 || g_c[0].cost != to[i] || g_log[0] != 0) return Fail("another change", i);
        for (k = 0; k < 5; ++k) if (g_counter[k]->count != (k ? 1 : 2) || !Freed(g_counter[k], 0)) return Fail("a contraction's count", k);
    }
    Start(costs, 1); Pointer one = { &g_c[0], g_counter[0] }; ++g_counter[0]->count; g_c[0].cost = 3;
    g_watch = 1; Update(&g_primitive, 0, &one); g_watch = 0; if (!Tree("0:3 ") || g_counter[0]->count != 2) return Fail("the only contraction", 0);
    Start(costs, 5); Pointer gone = { &g_c[2], g_counter[2] }; ++g_counter[2]->count; g_c[2].exists = 0; g_c[2].cost = 1;
    g_watch = 1; Update(&g_primitive, 0, &gone); g_watch = 0; if (!Tree("1:2 0:4 4:5 2:6 3:8 ") || g_count != 11 || g_counter[2]->count != 2) return Fail("one that does not exist", 0);
    Start(costs, 5); g_counter[1] = 0; g_c[1].place->counter = 0; Pointer bare = { &g_c[1], 0 }; g_c[1].cost = 7;
    g_watch = 1; Update(&g_primitive, 0, &bare); g_watch = 0; if (!Tree("0:4 4:5 2:6 1:7 3:8 ")) return Fail("a pointer without a count", 0);
    printf("00ac8a60_TEST PASS\n");
    return 0;
}
