// PKCTRRedblackTree::CountNodes(PKCTRRedblackNode* node, long* counter) -- adds the number of nodes of the subtree at node to *counter
// Leaf: ?CountNodes@PKCTRRedblackTree@@QAEXPAUPKCTRRedblackNode@@PAJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C18DF0, 48 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. a helper of the class with the table 0x012B2F0C, that of libpk/PKCTRRedblackTree.h (its functions log as ".\\PKCTRRedblackTree.cpp").
// Naming (kit NE3_CONTAINERS_1, 2026-12-23): the class was named by address in this row (PKCTRRedblackTree_00c18df0); the landed tables and callers use the class of the header.
// Shape: the right-hand recursion is the loop.
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PKCTRREDBLACKTREE_MEMBERS
#include "libpk/PKCTRRedblackTree.h"

void PKCTRRedblackTree::CountNodes(PKCTRRedblackNode* node, long* counter)
{
    while (node != &Sentinel) {
        CountNodes(node->Left, counter);
        ++*counter;
        node = node->Right;
    }
}
