// Free __stdcall comparison of the member at +0xc of two objects: a == b.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c230a0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?IsEqual@CVtable_012b3860@@UBEHPBX0@Z
// Flags: /O2 /Oy /W3
// Descriptive: sound event list 012b3860, slot 0. Item fields are named by position.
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

int CVtable_012b3860::IsEqual(const void* a, const void* b) const
{
    const CUnprovenListItem_012b3a38* first = static_cast<const CUnprovenListItem_012b3a38*>(a);
    const CUnprovenListItem_012b3a38* second = static_cast<const CUnprovenListItem_012b3a38*>(b);
    return first->Field0c == second->Field0c;
}
