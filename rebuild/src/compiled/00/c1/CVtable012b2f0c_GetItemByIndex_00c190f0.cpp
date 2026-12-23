// PKCTRRedblackTree::GetItemByIndex(long index) -- the index-th item in order, 0 when there are fewer
// Leaf: ?GetItemByIndex@PKCTRRedblackTree@@UAEPAXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C190F0, 31 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. slot 9 of the table 0x012B2F0C, that of libpk/PKCTRRedblackTree.h (its functions log as ".\\PKCTRRedblackTree.cpp").
// Naming (kit NE3_CONTAINERS_1, 2026-12-23): it stood as CVtable_012b2f0c::GetItemByIndex, and called 0x00C18D90 by a second name.
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PKCTRREDBLACKTREE_MEMBERS
#include "libpk/PKCTRRedblackTree.h"

void* PKCTRRedblackTree::GetItemByIndex(long index)
{
    long counter = 0;
    return FindNth(Root, index, &counter);
}
