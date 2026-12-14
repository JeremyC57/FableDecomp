// Leaf: ?IsEqual@CVtable_012b3ec8@@UBEHPBX0@Z
// Flags: /O2 /Oy /W3
// Descriptive: sound event list 012b3ec8, slot 0. Item fields are named by position.
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE
#define FABLE_RETAIL_LIBPK_EVENT_LISTS_PASS33
#include "libpk/CSoundEventSet.h"

class CUnprovenListItem_012b3938 {
public:
    virtual const unsigned long& Get() const;
};

typedef const unsigned long& (CUnprovenListItem_012b3938::*Getter)() const;

int CVtable_012b3ec8::IsEqual(const void* a, const void* b) const
{
    const Getter get = &CUnprovenListItem_012b3938::Get;
    unsigned long x = (static_cast<const CUnprovenListItem_012b3938*>(a)->*get)();
    return x == (static_cast<const CUnprovenListItem_012b3938*>(b)->*get)();
}
