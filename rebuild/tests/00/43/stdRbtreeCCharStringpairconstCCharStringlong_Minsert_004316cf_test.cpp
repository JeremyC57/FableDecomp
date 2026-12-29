// Behaviour test for 0x004316CF _Rb_tree<CCharString, pair<const CCharString, long>, ..>::_M_insert(x, y, value, w), linked with the row's own object: on which side of y
// the new node hangs, the header's three links, the new node's own links, the rebalance over the root and the count.
#pragma comment(linker, "/alternatename:@Row@28=?_M_insert@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@J@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBVCCharString@@J@2@0@Z")
#pragma comment(linker, "/alternatename:?_M_create_node@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@IAEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@J@std@@@2@ABU?$pair@$$CBVCCharString@@J@2@@Z=@CreateNode@12")
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=_Rebalance_")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct SNode; 
#pragma pack(push, 1)
struct SText { const char* Chars; unsigned long Length; unsigned long Room; unsigned char Fast; long Refs; };   // CCharStringData, 17 bytes
#pragma pack(pop)
struct SPair { SText* Key; long Value; };                                   // pair<const CCharString, long>
struct SNode { bool Black; SNode* Parent; SNode* Left; SNode* Right; SPair Item; };   // colour +0, parent +4, left +8, right +0x0c, value +0x10
struct STree { SNode* Header; unsigned long Count; long Less; };
static int g_line = 0;
#define NEED(x) if (!(x)) { if (!g_line) g_line = __LINE__; }
extern "C" void __cdecl Unexpected() { printf("FAIL a call that is not expected\n"); exit(1); }
static void Text(SText& t, const char* chars) { t.Chars = chars; t.Length = (unsigned long)strlen(chars); t.Refs = 1; }
static void Put(SNode& n, bool black, SNode* parent, SNode* left, SNode* right) { n.Black = black; n.Parent = parent; n.Left = left; n.Right = right; }
static int Done(const char* pass) { if (g_line) { printf("FAIL line %d\n", g_line); return 1; } printf("%s\n", pass); return 0; }
static SNode h, y, z; static STree g_tree; static SPair g_item; static int g_creates, g_rebalances;
extern "C" SNode* __fastcall CreateNode(STree* tree, int, const SPair* v) { ++g_creates; NEED(tree == &g_tree && v == &g_item); return &z; }   // 0x00431773
extern "C" void __cdecl Rebalance_(SNode* x, SNode** root)
{
    ++g_rebalances; NEED(x == &z && root == &h.Parent && g_tree.Count == 6);   // the node hangs already, the count follows
    NEED(z.Parent != 0 && z.Left == 0 && z.Right == 0);
}
extern "C" SNode** __fastcall Row(STree* tree, int, SNode** result, SNode* x, SNode* y, const SPair* v, SNode* w);
static SNode other;
static void Start(SNode* leftmost, SNode* rightmost)
{
    Put(y, true, &h, 0, 0); Put(z, true, 0, &other, &other); Put(h, false, &y, leftmost, rightmost);
    g_tree.Header = &h; g_tree.Count = 6; g_creates = g_rebalances = 0;
}
static void Try(SNode* x, SNode* under, SNode* w)
{
    SNode* r = 0;
    NEED(Row(&g_tree, 0, &r, x, under, &g_item, w) == &r && r == &z && g_creates == 1 && g_rebalances == 1 && g_tree.Count == 7 && g_tree.Header == &h);
    NEED(z.Parent == under && z.Left == 0 && z.Right == 0);
}
int main()
{
    SText m, m2, a, q; Text(m, "m"); Text(m2, "m"); Text(a, "a"); Text(q, "q"); y.Item.Key = &m;
    g_item.Key = &a;
    Start(&h, &h); h.Parent = 0; Try(0, &h, 0); NEED(h.Parent == &z && h.Left == &z && h.Right == &z);              // the first node
    Start(&y, &y); Try(0, &y, 0); NEED(y.Left == &z && y.Right == 0 && h.Left == &z && h.Right == &y && h.Parent == &y);   // smaller: left, the new leftmost
    Start(&other, &y); Try(0, &y, 0); NEED(y.Left == &z && h.Left == &other && h.Right == &y);
    Start(&y, &y); Try(0, &y, &y); NEED(y.Right == &z && y.Left == 0 && h.Right == &z && h.Left == &y);             // w asks for the right side
    g_item.Key = &q;
    Start(&y, &y); Try(0, &y, 0); NEED(y.Right == &z && y.Left == 0 && h.Right == &z && h.Left == &y && h.Parent == &y);   // greater: right, the new rightmost
    Start(&y, &other); Try(0, &y, 0); NEED(y.Right == &z && h.Right == &other);
    Start(&y, &y); Try(&other, &y, 0); NEED(y.Left == &z && y.Right == 0 && h.Left == &z && h.Right == &y);         // x asks for the left side
    g_item.Key = &m;
    Start(&y, &y); Try(0, &y, 0); NEED(y.Right == &z && y.Left == 0);                                              // equal: right
    g_item.Key = &m2;
    Start(&y, &y); Try(0, &y, 0); NEED(y.Right == &z && y.Left == 0);                                              // the same letters in another text: right
    g_item.Key = 0;
    Start(&y, &y); Try(0, &y, 0); NEED(y.Left == &z && y.Right == 0);                                              // no text data: smaller
    return Done("004316cf_TEST PASS");
}
