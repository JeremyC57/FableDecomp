// Leaf: ?FindByKey@CVtable_012b7ca0@@UAEPAVCUnprovenListItem_012b7bc8@@PBX@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk list slot 17 of the ambient emitter at 012b7ca0.
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_AMBIENT_LISTS_PASS33
#include "libpk/PKCTRRedblackTree.h"

CUnprovenListItem_012b7bc8* CVtable_012b7ca0::FindByKey(const void* key)
{
    return static_cast<CUnprovenListItem_012b7bc8*>(m_pImpl->FindByKey(this, key));
}
