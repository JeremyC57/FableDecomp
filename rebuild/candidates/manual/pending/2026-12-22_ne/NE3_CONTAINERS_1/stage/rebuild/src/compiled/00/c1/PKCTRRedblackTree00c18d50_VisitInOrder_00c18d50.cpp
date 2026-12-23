// PKCTRRedblackTree::VisitInOrder(PKCTRRedblackNode* node, void* visitor) -- shows the visitor every item of the subtree at node, in order
// Leaf: ?VisitInOrder@PKCTRRedblackTree@@QAEXPAUPKCTRRedblackNode@@PAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C18D50, 56 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. a helper of the class with the table 0x012B2F0C, that of libpk/PKCTRRedblackTree.h (its functions log as ".\\PKCTRRedblackTree.cpp").
// Naming (kit NE3_CONTAINERS_1, 2026-12-23): the class was named by address in this row (PKCTRRedblackTree_00c18d50); the landed tables and callers use the class of the header.
// Shape: the right-hand recursion is the loop. The visitor (libpk/PKCTRList.h, table 0x012B1C90) gets the address of the node's item; the parameter is `void*` as in ForEach.
#define FABLE_RETAIL_ITEM_ADAPTERS                     // CVtable_012b1c90, the container visitor
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PKCTRREDBLACKTREE_MEMBERS
#include "libpk/PKCTRRedblackTree.h"

void PKCTRRedblackTree::VisitInOrder(PKCTRRedblackNode* node, void* visitor)
{
    while (node != &Sentinel) {
        VisitInOrder(node->Left, visitor);
        static_cast<CVtable_012b1c90*>(visitor)->Visit(&node->Key);
        node = node->Right;
    }
}
