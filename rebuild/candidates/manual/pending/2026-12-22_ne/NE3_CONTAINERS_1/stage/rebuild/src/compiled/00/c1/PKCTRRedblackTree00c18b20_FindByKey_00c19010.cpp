// PKCTRRedblackTree::FindByKey(void* comparator, const void* key) -- the item with this key, 0 without one; remembers the node of the hit in LastFound
// Leaf: ?FindByKey@PKCTRRedblackTree@@UAEPAXPAXPBX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C19010, 103 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. slot 8 of the table 0x012B2F0C, that of libpk/PKCTRRedblackTree.h (its functions log as ".\\PKCTRRedblackTree.cpp").
// Naming (kit NE3_CONTAINERS_1, 2026-12-23): the class was named by address in this row (PKCTRRedblackTree_00c18b20); the landed tables and callers use the class of the header.
// Shape: the comparator is the list (CTypedListBase, slots 2 and 3).
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PKCTRREDBLACKTREE_MEMBERS
#include "libpk/PKCTRRedblackTree.h"

void* PKCTRRedblackTree::FindByKey(void* comparator, const void* key)
{
    const CTypedListBase* list = static_cast<const CTypedListBase*>(comparator);
    PKCTRRedblackNode* node = Root;
    while (node != &Sentinel) {
        if (list->IsKeyEqual(key, node->Key)) {
            LastFound = node;
            return node->Key;
        }
        if (list->IsKeyLess(key, node->Key))
            node = node->Left;
        else
            node = node->Right;
    }
    return 0;
}
