// Links the row's object: the tree of map<CCharString, pair<long, CDateAndTime>>, _M_insert(x, y, value, w). Expected: a node of 0x34 bytes with a copy of the value hangs below y, on the left when y is the header, x is given or the name is less than that of y (and w is not given), else on the right; first, last and root of the header follow; then the tree is balanced and the count goes up.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
// The test's own heap: slots of 256 bytes, taken in turn, so that a block given back is not used again soon; it is filled, and it must not come back twice.
static char g_arena[4096 * 256], g_last[256]; static int g_slots[4096], g_sizes[4096]; static int g_turn, g_mallocs, g_frees; static bool g_full;       // g_last: what the block held that was given back last
extern "C" void* __cdecl malloc(size_t size)
{
    if (g_full) return 0; int need = (int)((size + 255) / 256) + (size == 0), tried, k; ++g_mallocs;
    for (tried = 0; tried < 4096; ++tried, g_turn = (g_turn + 1) % 4096) {
        if (g_turn + need > 4096) continue; for (k = 0; k < need && !g_slots[g_turn + k]; ++k) ; if (k < need) continue;
        for (k = 0; k < need; ++k) g_slots[g_turn + k] = -1; char* p = g_arena + 256 * g_turn; g_slots[g_turn] = need; g_sizes[g_turn] = (int)size; g_turn = (g_turn + need) % 4096; std::memset(p, 0xCD, 256 * need); return p;
    }
    std::exit(3); return 0;
}
static int Find(const void* p) { int at = (int)((const char*)p - g_arena); return at >= 0 && at < 4096 * 256 && at % 256 == 0 && g_slots[at / 256] > 0 ? at / 256 : -1; }
static bool Live(const void* p) { return Find(p) >= 0; }
static size_t Size(const void* p) { int i = Find(p); return i < 0 ? 0 : g_sizes[i]; }
extern "C" void __cdecl free(void* p)
{
    if (!p) return; int i = Find(p), k; CHECK(i >= 0); if (i < 0) return; std::memcpy(g_last, p, 256); int slots = g_slots[i]; for (k = 0; k < slots; ++k) g_slots[i + k] = 0; ++g_frees; std::memset(p, 0xDD, 256 * slots);
}
void* __cdecl operator new(size_t size) { return malloc(size); }
void __cdecl operator delete(void* p) { free(p); }
void* __cdecl operator new[](size_t size) { return malloc(size); }
void __cdecl operator delete[](void* p) { free(p); }
static int LiveBlocks() { int n = 0; for (int i = 0; i < 4096; ++i) n += g_slots[i] > 0; return n; }
static void Reset() { g_mallocs = g_frees = 0; }
static int g_skew; static int Skew(int n) { return g_skew == 0 ? n / 2 : g_skew == 1 ? 0 : g_skew == 2 ? n - 1 : (n * 7 + 3) % n; }
struct Text { const char* Chars; };                                  // a string is a pointer to its data, no pointer is the empty string and less than every other one; the characters compare as signed ones
static Text g_texts[10] = { { "\x80" }, { "\x80z" }, { "" }, { "A" }, { "Aa" }, { "B" }, { "a" }, { "ab" }, { "b" }, { "b1" } }, g_twins[10];   // in rising order; the twins have the same characters
static Text* Key(int rank) { return rank == 0 ? 0 : &g_texts[rank - 1]; }
static Text* Twin(int rank) { if (rank == 0) return 0; g_twins[rank - 1] = g_texts[rank - 1]; return &g_twins[rank - 1]; }
struct Node { long Color; Node *Parent, *Left, *Right; Text* Name; long Value[8]; };        // STLport's tree node with the pair behind it, 0x34 bytes
struct Tree { Node* Header; long Count; long Compare; };
static Node g_nodes[12], g_header; static int g_ranks[12];
static Node* Build(int first, int last, Node* up) { if (first >= last) return 0; int m = first + Skew(last - first); Node* n = &g_nodes[m]; n->Color = 1; n->Name = Key(g_ranks[m]); n->Parent = up; n->Left = Build(first, m, n); n->Right = Build(m + 1, last, n); return n; }
static void Make(Tree& t, int bits)                                  // the names whose bits are set
{
    int n = 0, r; for (r = 0; r <= 10; ++r) if (bits >> r & 1) g_ranks[n++] = r;
    std::memset(&g_header, 0, sizeof g_header); g_header.Parent = Build(0, n, &g_header); g_header.Left = n ? g_nodes : &g_header; g_header.Right = n ? g_nodes + n - 1 : &g_header; t.Header = &g_header; t.Count = n; t.Compare = 0x55;
}
static Node* At(int bits, int rank) { int n = 0; if (!(bits >> rank & 1)) return 0; for (int r = 0; r < rank; ++r) n += bits >> r & 1; return g_nodes + n; }
extern "C" void* __fastcall Row(void* self, int, void** result, Node* x, Node* y, Node* value, Node* w);
#pragma comment(linker, "/alternatename:@Row@28=?_M_insert@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@2@0@Z")
static Tree g_tree; static int g_copies, g_balanced; static Node* g_made; static long g_first;
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@Copy@12")
extern "C" void* __fastcall Copy(Text** self, int, Text* const* from) { ++g_copies; *self = *from; return self; }
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=_Balance")
extern "C" void __cdecl Balance(Node* node, Node*& root) { ++g_balanced; g_made = node; CHECK(&root == &g_header.Parent); CHECK(node->Left == 0 && node->Right == 0); CHECK(g_tree.Count + 1 == g_balanced + g_first); }
int main()
{
    int bits, r, side, i;
    for (bits = 0; bits < 2048; bits += 5) for (r = 0; r <= 10; ++r) for (side = 0; side < 4; ++side) {
        Make(g_tree, bits); int n = g_tree.Count, at = n ? (bits + r) % n : 0; Node* y = n ? g_nodes + at : &g_header; Node *left = y->Left, *right = y->Right, *first = g_header.Left, *last = g_header.Right, *root = g_header.Parent; void* result = 0;
        struct { Text* Name; long Value[8]; } value; value.Name = Key(r); for (i = 0; i < 8; ++i) value.Value[i] = 100 * r + i; g_copies = g_balanced = 0; g_first = n; Node* x = side & 1 ? y : 0; Node* w = side & 2 ? y : 0;
        CHECK(Row(&g_tree, 0, &result, x, y, (Node*)&value, w) == &result); CHECK(result == g_made); CHECK(g_copies == 1 && g_balanced == 1); CHECK(g_tree.Count == n + 1); CHECK(Size(g_made) == 0x34);
        CHECK(g_made->Name == value.Name && g_made->Parent == y); for (i = 0; i < 8; ++i) CHECK(g_made->Value[i] == value.Value[i]); for (i = 0; i < 16; ++i) CHECK(((char*)g_made)[0x34 + i] == (char)0xCD);
        bool on_left = n == 0 || !w && (x || r < g_ranks[at]);
        if (n == 0) { CHECK(g_header.Left == g_made && g_header.Parent == g_made && g_header.Right == g_made); }
        else {
            CHECK(y->Left == (on_left ? g_made : left) && y->Right == (on_left ? right : g_made)); CHECK(g_header.Parent == root);
            CHECK(g_header.Left == (on_left && y == first ? g_made : first)); CHECK(g_header.Right == (!on_left && y == last ? g_made : last));
        }
        free(g_made); Reset();
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("007203a0_TEST PASS\n");
    return 0;
}
