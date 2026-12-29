// Behaviour test for 0x0079F210, linked with the row object: the const find(const key&) of the tree of std::set<CThing*> answers the node of the key, the header node for
// a key that is not there or an empty tree, and compares the pointers unsigned; it changes nothing in the tree.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE
#include "stlport/fable_map.h"
#include <stdio.h>
#include <string.h>

class CThing;
typedef std::_Rb_tree<CThing*, CThing*, std::_Identity<CThing*>, std::less<CThing*>, std::allocator<CThing*> > CThingTree;
typedef std::_Rb_tree_node<CThing*> CNode;
static CThing* Thing(unsigned long address) { return reinterpret_cast<CThing*>(address); }

static struct { CNode* Header; unsigned long Count; unsigned long Rest; } g_tree;
static bool Finds(unsigned long address, const CNode* want)
{
    CThing* key = Thing(address);
    CThingTree::const_iterator it = reinterpret_cast<const CThingTree*>(&g_tree)->find(key);
    return it._M_node == want && key == Thing(address);
}

int main()
{
    // 0x8 0x10 0x20 0x80000000 0xF0000000 0xFFFFFFF0, the root is 0x80000000
    static CNode h, n[6], copy[6];
    static const unsigned long key[6] = { 0x80000000u, 0x10u, 0xF0000000u, 0x8u, 0x20u, 0xFFFFFFF0u };
    int i;
    for (i = 0; i < 6; ++i) n[i]._M_value_field = Thing(key[i]);
    n[0]._M_parent = &h; n[0]._M_left = &n[1]; n[0]._M_right = &n[2];
    n[1]._M_parent = &n[0]; n[1]._M_left = &n[3]; n[1]._M_right = &n[4];
    n[2]._M_parent = &n[0]; n[2]._M_right = &n[5];
    n[3]._M_parent = n[4]._M_parent = &n[1]; n[5]._M_parent = &n[2];
    h._M_parent = &n[0]; h._M_left = &n[3]; h._M_right = &n[5];
    memcpy(copy, n, sizeof(n));
    g_tree.Header = &h; g_tree.Count = 6; g_tree.Rest = 0x5A5A5A5A;
    int bad = 0;
    for (i = 0; i < 6; ++i) if (!Finds(key[i], &n[i])) bad |= 1;
    static const unsigned long miss[7] = { 0u, 0x4u, 0x11u, 0x7FFFFFFFu, 0x90000000u, 0xFFFFFFEFu, 0xFFFFFFFFu };
    for (i = 0; i < 7; ++i) if (!Finds(miss[i], &h)) bad |= 2;
    h._M_parent = 0;                                            // an empty tree
    if (!Finds(0x10u, &h)) bad |= 4;
    if (memcmp(copy, n, sizeof(n)) != 0 || g_tree.Header != &h || g_tree.Count != 6 || g_tree.Rest != 0x5A5A5A5A) bad |= 8;
    if (bad) { printf("0079f210_TEST FAIL %d\n", bad); return 1; }
    printf("0079f210_TEST PASS\n");
    return 0;
}
