// PKCTRRedblackTree::GetCount() -- the number of items, counted by a walk over the tree
// Leaf: ?GetCount@PKCTRRedblackTree@@UAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C19130, 27 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. slot 10 of the table 0x012B2F0C, that of libpk/PKCTRRedblackTree.h (its functions log as ".\\PKCTRRedblackTree.cpp").
// Naming (kit NE3_CONTAINERS_1, 2026-12-23): the class was named by address in this row (PKCTRRedblackTree_00c18df0); the landed tables and callers use the class of the header.
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PKCTRREDBLACKTREE_MEMBERS
#include "libpk/PKCTRRedblackTree.h"

long PKCTRRedblackTree::GetCount()
{
    long count = 0;
    CountNodes(Root, &count);
    return count;
}
