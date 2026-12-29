// Links the row's object: std::_Rb_tree::insert_unique of the map of code sections. A new key is given to _M_insert (stood in for here) with its place, a known one gives its node and false.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
struct Node { long Color; Node *Parent, *Left, *Right; unsigned long Key; long Start, End; unsigned char Loaded, pad[3]; long Size; };   // 0x24 bytes
struct Tree { Node* Header; unsigned long Count; };
struct Result { Node* At; unsigned char Added; char pad[3]; };
extern "C" Result* __fastcall Row(Tree* self, int, Result* result, const unsigned long* value);
#pragma comment(linker, "/alternatename:@Row@16=?insert_unique@?$_Rb_tree@KU?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@U?$_Select1st@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@2@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@2@@Z")
static void Leaf(Node* n, unsigned long key, Node* parent) { n->Color = 1; n->Parent = parent; n->Left = n->Right = 0; n->Key = key; }
static Tree g_tree; static Node g_header, g_nodes[4], g_new, *g_x, *g_y; static const unsigned long* g_value; static int g_inserts = 0;
extern "C" Node** __fastcall Insert(Tree* self, int, Node** result, Node* x, Node* y, const unsigned long* value, Node* w)
{ CHECK(self == &g_tree && w == 0 && value == g_value); ++g_inserts; g_x = x; g_y = y; *result = &g_new; return result; }
#pragma comment(linker, "/alternatename:?_M_insert@?$_Rb_tree@KU?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@U?$_Select1st@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@2@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@2@0@Z=@Insert@28")
static void Put(unsigned long key, Node* x, Node* y)                  // expected: a call of _M_insert with these two
{
    unsigned long value[5] = { key, 0, 0, 0, 0 }; Result r; std::memset(&r, 0xCC, sizeof r); g_value = value; g_inserts = 0; g_x = g_y = &g_new;
    CHECK(Row(&g_tree, 0, &r, value) == &r); CHECK(g_inserts == 1 && g_x == x && g_y == y && r.At == &g_new && r.Added == 1 && r.pad[0] == (char)0xCC);
}
static void Known(unsigned long key, Node* n)
{
    unsigned long value[5] = { key, 0, 0, 0, 0 }; Result r; std::memset(&r, 0xCC, sizeof r); g_value = value; g_inserts = 0;
    CHECK(Row(&g_tree, 0, &r, value) == &r); CHECK(g_inserts == 0 && r.At == n && r.Added == 0 && r.pad[0] == (char)0xCC);
}
int main()
{
    Node* n = g_nodes;
    g_tree.Header = &g_header; g_header.Color = 0; g_header.Parent = 0; g_header.Left = g_header.Right = &g_header;
    Put(5, &g_header, &g_header);                                    // the empty tree
    Leaf(n, 20, &g_header); Leaf(n + 1, 10, n); Leaf(n + 2, 30, n); Leaf(n + 3, 15, n + 1);
    g_header.Parent = n; n[0].Left = n + 1; n[0].Right = n + 2; n[1].Right = n + 3; g_header.Left = n + 1; g_header.Right = n + 2;
    Put(5, n + 1, n + 1); Put(12, 0, n + 3); Put(17, 0, n + 3); Put(25, 0, n + 2); Put(35, 0, n + 2);
    Known(10, n + 1); Known(15, n + 3); Known(20, n); Known(30, n + 2);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("009f1040_TEST PASS\n");
    return 0;
}
