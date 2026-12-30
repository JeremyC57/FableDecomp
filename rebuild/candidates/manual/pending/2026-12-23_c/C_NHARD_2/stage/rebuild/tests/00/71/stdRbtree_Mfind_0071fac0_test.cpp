// Links the row's object: the tree of map<CCharString, pair<long, CDateAndTime>>, _M_find(name). Expected for every set of names and every form of the tree: the node with the name (by its characters, not by the pointer), else the header.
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
extern "C" void* __fastcall Row(const void* self, int, Text* const& name);
#pragma comment(linker, "/alternatename:@Row@12=??$_M_find@VCCharString@@@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@1@ABVCCharString@@@Z")
int main()
{
    Tree t; int bits, r;
    for (g_skew = 0; g_skew < 4; ++g_skew) for (bits = 0; bits < 2048; bits += g_skew ? 7 : 1) { Make(t, bits); for (r = 0; r <= 10; ++r) { Text* name = Twin(r); void* want = At(bits, r) ? (void*)At(bits, r) : &g_header; CHECK(Row(&t, 0, name) == want); name = Key(r); CHECK(Row(&t, 0, name) == want); } }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0071fac0_TEST PASS\n");
    return 0;
}
