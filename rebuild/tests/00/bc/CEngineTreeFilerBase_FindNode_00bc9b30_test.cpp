#include <stdio.h>
#define FABLE_RETAIL_PASS31_TREEFILER_CONSTRUCTOR
// 00bc9b30 CEngineTreeFilerBase::FindNode
// Flags: default
// Leaf: ?FindNode@CEngineTreeFilerBase@@AAEPAUCNodeHeader@1@PAU21@PAK@Z
#define FABLE_RETAIL_CENGINETREEFILER_NODEHEADER_STRUCT
#define FABLE_RETAIL_CENGINETREEFILER_INLINES
#define FABLE_RETAIL_CENGINETREEFILER_FINDNODE_DECLONLY
#include "engine/CEngineTreeFiler.h"

CEngineTreeFilerBase::CNodeHeader* CEngineTreeFilerBase::FindNode(CNodeHeader* node, unsigned long* key)
{
    if (node->IsLeaf)
        return node;
    unsigned long lookup = (key[node->KeyOffset] >> node->KeyBitStart) & ((1UL << node->KeyBitCount) - 1);
    CNodeHeader** table = reinterpret_cast<CNodeHeader**>(node + 1);
    if (table[lookup])
        return FindNode(table[lookup], key);
    return 0;
}

static int errors;
CEngineTreeFilerBase::CEngineTreeFilerBase() : BaseNode(0), KeySize(2)
{
    struct Branch { CNodeHeader node; CNodeHeader* children[4]; };
    Branch root = { {0}, {0} }, middle = { {0}, {0} };
    CNodeHeader left = {0}, right = {0};
    unsigned long key[] = { 1UL << 27, 0x16 };
    left.IsLeaf=1;
    right.IsLeaf=1;
    root.node.KeyOffset=1;
    root.node.KeyBitStart=1;
    root.node.KeyBitCount=2;
    middle.node.KeyOffset=0;
    middle.node.KeyBitStart=27;
    middle.node.KeyBitCount=1;
    root.children[3]=&middle.node;
    middle.children[1]=&left;
    middle.children[0]=&right;
    if (FindNode(&left,key)!=&left) ++errors;
    if (FindNode(&root.node,key)!=&left) ++errors;
    key[0]=0;
    if (FindNode(&root.node,key)!=&right) ++errors;
    key[1]=0x14;
    if (FindNode(&root.node,key)!=0) ++errors;
    key[1]=0x16;
    middle.children[0]=0;
    if (FindNode(&root.node,key)!=0) ++errors;
    root.node.KeyBitCount=0;
    root.children[0]=&left;
    if (FindNode(&root.node,key)!=&left) ++errors;
}
int main() {
    CEngineTreeFilerBase tree;
    if (errors) return 1;
    puts("00bc9b30_TEST PASS");
    return 0;
}