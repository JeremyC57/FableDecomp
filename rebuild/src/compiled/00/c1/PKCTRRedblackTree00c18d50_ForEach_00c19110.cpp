// PKCTRRedblackTree::ForEach(void* visitor) -- shows the visitor every item in order
// Leaf: ?ForEach@PKCTRRedblackTree@@UAEXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C19110, 17 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. slot 13 of the table 0x012B2F0C, that of libpk/PKCTRRedblackTree.h (its functions log as ".\\PKCTRRedblackTree.cpp").
// Naming (kit NE3_CONTAINERS_1, 2026-12-23): the class was named by address in this row (PKCTRRedblackTree_00c18d50); the landed tables and callers use the class of the header.
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PKCTRREDBLACKTREE_MEMBERS
#include "libpk/PKCTRRedblackTree.h"

void PKCTRRedblackTree::ForEach(void* visitor)
{
    VisitInOrder(Root, visitor);
}
