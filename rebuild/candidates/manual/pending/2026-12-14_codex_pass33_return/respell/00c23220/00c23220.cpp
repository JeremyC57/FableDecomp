// Leaf: ?IsLess@CVtable_012b38a8@@UBEHPBX0@Z
// Flags: /O2 /Oy /W3
// Descriptive: sound event list 012b38a8, slot 1. Item fields are named by position.
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE
#define FABLE_RETAIL_LIBPK_EVENT_LISTS_PASS33
#include "libpk/CSoundEventSet.h"

class CUnprovenListItem_012b3a38 {
public:
    unsigned long Field00;
    unsigned char Unrecovered[8];
    unsigned long Field0c;
    unsigned long Field10;
};

int CVtable_012b38a8::IsLess(const void* a, const void* b) const
{
    const CUnprovenListItem_012b3a38* first = static_cast<const CUnprovenListItem_012b3a38*>(a);
    const CUnprovenListItem_012b3a38* second = static_cast<const CUnprovenListItem_012b3a38*>(b);
    if (first->Field10 != second->Field10)
        return first->Field10 < second->Field10;
    return first < second;
}
