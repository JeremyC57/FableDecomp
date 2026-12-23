// PKCTRRedblackTree::FindNth(PKCTRRedblackNode* node, long index, long* counter) -- the index-th item of the subtree at node in order, counting in *counter; 0 when it has fewer
// Leaf: ?FindNth@PKCTRRedblackTree@@QAEPAXPAUPKCTRRedblackNode@@JPAJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C18D90, 86 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. a helper of the class with the table 0x012B2F0C, that of libpk/PKCTRRedblackTree.h (its functions log as ".\\PKCTRRedblackTree.cpp").
// Naming (kit NE3_CONTAINERS_1, 2026-12-23): the class was named by address in this row (PKCTRRedblackTree_00c18d90); the landed tables and callers use the class of the header.
// Shape: written fully recursive; VC7.1 turns the right-hand tail call into the loop back to the entry test. The `while` form merges the two exits and differs.
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PKCTRREDBLACKTREE_MEMBERS
#include "libpk/PKCTRRedblackTree.h"

void* PKCTRRedblackTree::FindNth(PKCTRRedblackNode* node, long index, long* counter)
{
    if (node == &Sentinel)
        return 0;
    void* key = FindNth(node->Left, index, counter);
    if (key)
        return key;
    if (*counter == index)
        return node->Key;
    ++*counter;
    return FindNth(node->Right, index, counter);
}
