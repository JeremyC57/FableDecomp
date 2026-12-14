// Leaf: ?IsLess@CVtable_012b7ca0@@UBEHPBX0@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk list slot 1 of the ambient emitter at 012b7ca0.
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_AMBIENT_LISTS_PASS33
#include "libpk/PKCTRRedblackTree.h"

// Only the key field at +4 is needed by the comparators.
class CUnprovenListItem_012b7bc8 {
public:
    unsigned char Unrecovered[4];
    unsigned long Key;
};

int CVtable_012b7ca0::IsLess(const void* a, const void* b) const
{
    const CUnprovenListItem_012b7bc8* first = static_cast<const CUnprovenListItem_012b7bc8*>(a);
    const CUnprovenListItem_012b7bc8* second = static_cast<const CUnprovenListItem_012b7bc8*>(b);
    if (first->Key != second->Key)
        return first->Key < second->Key;
    return first < second;
}
