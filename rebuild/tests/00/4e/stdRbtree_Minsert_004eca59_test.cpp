// Behaviour test for 0x004ECA59: the tree insert _M_insert of std::_Rb_tree<EObjectAugmentationType, pair<EObjectAugmentationType const, CObjectAugmentationParticleSet>, _Select1st<pair<EObjectAugmentationType const, CObjectAugmentationParticleSet> >, less<EObjectAugmentationType >, allocator<pair<EObjectAugmentationType const, CObjectAugmentationParticleSet> > >
// linked with the row's own object: where the new node is linked, what the header learns, the count, the call of _Rebalance and the iterator given back
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct SNode {
    long          Color;       // +0x00
    SNode*        Parent;      // +0x04
    SNode*        Left;        // +0x08
    SNode*        Right;       // +0x0C
    long          Key;         // +0x10
    unsigned char Value[44];   // +0x14, what the copy constructor of CObjectAugmentationParticleSet writes
};
struct SPair { long Key; unsigned char Value[44]; };
struct STree { SNode* Header; unsigned long Count; };
static SNode* g_rebalanced; static SNode** g_root; static int g_rebalances;
static SNode* g_links[4];                                                      // the new node's links and its parent's at the time of the call
extern "C" void __cdecl Rebalance(SNode* node, SNode*& root) { ++g_rebalances; g_rebalanced = node; g_root = &root; g_links[0] = node->Parent; g_links[1] = node->Left; g_links[2] = node->Right; }
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=_Rebalance")
static const void* g_copyFrom; static int g_copies;
struct SValue { unsigned char Bytes[44]; };
extern "C" SValue* __fastcall CopyValue(SValue* self, int, const SValue* from) { g_copyFrom = from; ++g_copies; *self = *from; return self; }   // the value's copy constructor
#pragma comment(linker, "/alternatename:??0CObjectAugmentationParticleSet@@QAE@ABV0@@Z=@CopyValue@12")
extern "C" void** __fastcall Function(STree* self, int, void** result, SNode* x, SNode* y, const SPair* value, SNode* w);
#pragma comment(linker, "/alternatename:@Function@28=?_M_insert@?$_Rb_tree@W4EObjectAugmentationType@@U?$pair@$$CBW4EObjectAugmentationType@@VCObjectAugmentationParticleSet@@@std@@U?$_Select1st@U?$pair@$$CBW4EObjectAugmentationType@@VCObjectAugmentationParticleSet@@@std@@@3@U?$less@W4EObjectAugmentationType@@@3@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCObjectAugmentationParticleSet@@@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EObjectAugmentationType@@VCObjectAugmentationParticleSet@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EObjectAugmentationType@@VCObjectAugmentationParticleSet@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBW4EObjectAugmentationType@@VCObjectAugmentationParticleSet@@@2@0@Z")

static SNode g_header, g_a, g_b;                                               // the header and two nodes of the tree: a (key 10) is the parent
static STree g_tree;
static void Reset()
{
    memset(&g_header, 0, sizeof(g_header)); memset(&g_a, 0, sizeof(g_a)); memset(&g_b, 0, sizeof(g_b));
    g_a.Key = 10; g_a.Parent = &g_header; g_header.Parent = &g_a; g_header.Left = &g_a; g_header.Right = &g_a;
    g_tree.Header = &g_header; g_tree.Count = 5; g_rebalances = 0; g_rebalanced = 0; g_root = 0; g_copies = 0; g_copyFrom = 0;
}
// one insert below y; x and w are only looked at as null or not null
static SNode* Insert(long key, SNode* x, SNode* y, SNode* w)
{
    SPair v; v.Key = key; for (int i = 0; i < (int)sizeof(v.Value); ++i) v.Value[i] = (unsigned char)(0x81 + i);
    void* result[2] = { 0, (void*)0x1234 };
    void** back = Function(&g_tree, 0, result, x, y, &v, w);
    SNode* node = (SNode*)result[0];
    CHECK(back == result && result[1] == (void*)0x1234);
    CHECK(node != 0 && node != &g_header && node != &g_a && node != &g_b);
    if (!node) exit(1);
    CHECK(node->Key == key && !memcmp(node->Value, v.Value, 44));
    CHECK(g_copies == 1 && g_copyFrom == v.Value);
    CHECK(node->Parent == y && node->Left == 0 && node->Right == 0);
    CHECK(g_rebalances == 1 && g_rebalanced == node && g_root == &g_header.Parent);
    CHECK(g_links[0] == y && g_links[1] == 0 && g_links[2] == 0);              // linked before the tree is balanced
    CHECK(g_tree.Count == 6 && g_tree.Header == &g_header);
    return node;
}
int main()
{
    SNode* n;
    // the empty tree: the node is root, leftmost and rightmost
    Reset(); g_header.Parent = 0; g_header.Left = g_header.Right = &g_header;
    n = Insert(3, 0, &g_header, 0); CHECK(g_header.Parent == n && g_header.Left == n && g_header.Right == n);
    // the header as parent goes left whatever x, w and the keys say
    Reset(); g_header.Key = 0; n = Insert(3, 0, &g_header, &g_b); CHECK(g_header.Parent == n && g_header.Left == n && g_header.Right == n);
    // smaller key: left child, new leftmost; the rightmost stays
    Reset(); n = Insert(9, 0, &g_a, 0); CHECK(g_a.Left == n && g_a.Right == 0 && g_header.Left == n && g_header.Right == &g_a && g_header.Parent == &g_a);
    // the same below a node that is not the leftmost one
    Reset(); g_header.Left = &g_b; n = Insert(9, 0, &g_a, 0); CHECK(g_a.Left == n && g_a.Right == 0 && g_header.Left == &g_b && g_header.Right == &g_a);
    // greater key: right child, new rightmost; the leftmost stays
    Reset(); n = Insert(11, 0, &g_a, 0); CHECK(g_a.Right == n && g_a.Left == 0 && g_header.Right == n && g_header.Left == &g_a && g_header.Parent == &g_a);
    // the same below a node that is not the rightmost one
    Reset(); g_header.Right = &g_b; n = Insert(11, 0, &g_a, 0); CHECK(g_a.Right == n && g_a.Left == 0 && g_header.Right == &g_b && g_header.Left == &g_a);
    // an equal key is not smaller: right
    Reset(); n = Insert(10, 0, &g_a, 0); CHECK(g_a.Right == n && g_a.Left == 0);
    // x given: left without a look at the keys
    Reset(); n = Insert(11, &g_b, &g_a, 0); CHECK(g_a.Left == n && g_a.Right == 0);
    // w given: right without a look at the keys, also with x
    Reset(); n = Insert(9, 0, &g_a, &g_b); CHECK(g_a.Right == n && g_a.Left == 0);
    Reset(); n = Insert(9, &g_b, &g_a, &g_b); CHECK(g_a.Right == n && g_a.Left == 0);
    // the keys are compared with their sign: -1 is smaller than 10
    Reset(); n = Insert((long)-1, 0, &g_a, 0); CHECK(g_a.Left == n && g_a.Right == 0);
    printf(g_fails ? "004eca59_TEST FAIL\n" : "004eca59_TEST PASS\n");
    return g_fails ? 1 : 0;
}
