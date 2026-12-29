// Links the row's object: std::_Rb_tree::_M_insert of the map of code sections. The new node goes left or right of its parent; the ends of the tree, the root and the count follow; the tree is balanced.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
struct Node { long Color; Node *Parent, *Left, *Right; unsigned long Key; long Start, End; unsigned char Loaded, pad[3]; long Size; };   // 0x24 bytes
struct Tree { Node* Header; unsigned long Count; };
extern "C" Node** __fastcall Row(Tree* self, int, Node** result, Node* x, Node* y, const long* value, Node* w);
#pragma comment(linker, "/alternatename:@Row@28=?_M_insert@?$_Rb_tree@KU?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@U?$_Select1st@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@2@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@2@0@Z")
static double g_room[8], g_heap[16384]; static size_t g_used = 0; static int g_mallocs = 0, g_copies = 0; static bool g_on = false, g_full = false;
extern "C" void* __cdecl malloc(size_t size)                         // the C library asks for memory, too: only while g_on is this the row
{
    if (!g_on) { char* at = (char*)g_heap + g_used; g_used += (size + 15) & ~7u; return at; }
    CHECK(size == sizeof(Node)); ++g_mallocs; std::memset(g_room, 0xCD, sizeof g_room); return g_full ? (char*)0 - 0x10 : (char*)g_room;
}
extern "C" void* __fastcall StringCopy(long* self, int, const long* other) { *self = *other + 1000; ++g_copies; return self; }        // a copied string is told by the 1000
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@StringCopy@12")
static void Leaf(Node* n, unsigned long key, Node* parent) { n->Color = 1; n->Parent = parent; n->Left = n->Right = 0; n->Key = key; }
static Node *g_balanced, **g_root;
extern "C" void __cdecl Rebalance(Node* x, Node** root) { g_balanced = x; g_root = root; }
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=_Rebalance")
static Node g_header, g_five, g_nine; static Tree g_tree;
static void Make(int nodes)                                           // the header and, by number: nothing, 5, or 5 with 9 on its right
{
    g_header.Color = 0; g_header.Parent = 0; g_header.Left = g_header.Right = &g_header; g_tree.Header = &g_header; g_tree.Count = nodes;
    if (nodes > 0) { Leaf(&g_five, 5, &g_header); g_header.Parent = g_header.Left = g_header.Right = &g_five; }
    if (nodes > 1) { Leaf(&g_nine, 9, &g_five); g_five.Right = g_header.Right = &g_nine; }
}
static Node* Put(Node* x, Node* y, long key, Node* w)
{
    long value[5] = { key, 5, 6, 1, 1234 }; Node* result = 0; unsigned long count = g_tree.Count; Node** back; g_balanced = 0; g_root = 0;
    g_on = true; back = Row(&g_tree, 0, &result, x, y, value, w); g_on = false; CHECK(back == &result);
    CHECK(result == (Node*)g_room && result->Key == (unsigned long)key && result->Size == 1234 && result->Parent == y && !result->Left && !result->Right);
    CHECK(g_balanced == result && g_root == &g_header.Parent && g_tree.Count == count + 1 && g_tree.Header == &g_header); return result;
}
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: tables and copies
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Never")
int main()
{
    Node* n; Node other;
    Make(0); n = Put(0, &g_header, 3, 0); CHECK(g_header.Left == n && g_header.Parent == n && g_header.Right == n);
    Make(0); n = Put(0, &g_header, 3, &other); CHECK(g_header.Left == n && g_header.Parent == n && g_header.Right == n);
    Make(1); n = Put(0, &g_five, 3, 0); CHECK(g_five.Left == n && !g_five.Right && g_header.Left == n && g_header.Right == &g_five && g_header.Parent == &g_five);
    Make(1); n = Put(0, &g_five, 7, 0); CHECK(g_five.Right == n && !g_five.Left && g_header.Right == n && g_header.Left == &g_five && g_header.Parent == &g_five);
    Make(1); n = Put(0, &g_five, 5, 0); CHECK(g_five.Right == n && !g_five.Left);                    // an equal key goes right
    Make(1); n = Put(&other, &g_five, 7, 0); CHECK(g_five.Left == n && !g_five.Right && g_header.Left == n);
    Make(1); n = Put(0, &g_five, 3, &other); CHECK(g_five.Right == n && !g_five.Left && g_header.Right == n);
    Make(2); n = Put(0, &g_nine, 7, 0); CHECK(g_nine.Left == n && !g_nine.Right && g_header.Left == &g_five && g_header.Right == &g_nine);
    Make(2); g_header.Right = &other; n = Put(0, &g_nine, 11, 0); CHECK(g_nine.Right == n && g_header.Right == &other && g_header.Left == &g_five);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("009f0fa0_TEST PASS\n");
    return 0;
}
