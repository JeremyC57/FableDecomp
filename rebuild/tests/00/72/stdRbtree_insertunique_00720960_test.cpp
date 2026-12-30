// Links the row's object: the tree of map<CCharString, pair<long, CDateAndTime>>, insert_unique(place, value). Expected for every set of names, every place and every name: where the place fits, the value is inserted beside it without a search; else the search from the root does it; a name that stands at the place gives the place.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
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
extern "C" void* __fastcall Row(void* self, int, void* result, void* place, Text* const* value);
#pragma comment(linker, "/alternatename:@Row@20=?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@2@@2@U32@ABU?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@2@@Z")
static long g_marker[4]; static int g_inserted; static void *g_x, *g_y, *g_w; static const void* g_v; static Tree g_tree;
#pragma comment(linker, "/alternatename:?_M_insert@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@2@0@Z=@Insert@28")
extern "C" void** __fastcall Insert(void* self, int, void** result, void* x, void* y, const void* value, void* w) { CHECK(self == &g_tree); ++g_inserted; g_x = x; g_y = y; g_v = value; g_w = w; *result = g_marker; return result; }
static int g_searched;
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@2@@Z=@Search@16")
extern "C" void** __fastcall Search(void* self, int, void** result, const void* value) { CHECK(self == &g_tree); ++g_searched; g_v = value; result[0] = g_marker + 1; result[1] = (void*)1; return result; }
int main()
{
    int bits, r, p, n;
    for (g_skew = 0; g_skew < 4; ++g_skew) for (bits = 0; bits < 2048; bits += g_skew ? 7 : 3) for (r = 0; r <= 10; ++r) {
        Make(g_tree, bits); n = g_tree.Count;
        for (p = 0; p <= n; ++p) {
            Text* value[9]; value[0] = r & 1 ? Twin(r) : Key(r); void* result = 0; g_inserted = g_searched = 0; Node* place = p == n ? &g_header : g_nodes + p;
            CHECK(Row(&g_tree, 0, &result, place, value) == &result);
            int here = p < n ? g_ranks[p] : 99, before = p > 0 ? g_ranks[p - 1] : -1, after = p + 1 < n ? g_ranks[p + 1] : 99; Node *x = 0, *y = 0, *w = 0;
            if (n == 0) ;                                              // an empty tree: the search
            else if (r == here) { CHECK(result == place && !g_inserted && !g_searched); continue; }
            else if (r < here && r > before) { if (p > 0 && !g_nodes[p - 1].Right) { y = g_nodes + p - 1; w = p == n ? place : y; } else if (p < n) x = y = place; }
            else if (r > here && r < after) { if (!place->Right) y = w = place; else x = y = g_nodes + p + 1; }
            if (y) { CHECK(g_inserted == 1 && !g_searched && result == g_marker); CHECK(g_x == x && g_y == y && g_w == w && g_v == value); }
            else { CHECK(g_searched == 1 && !g_inserted && result == g_marker + 1); CHECK(g_v == value); }
        }
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00720960_TEST PASS\n");
    return 0;
}
