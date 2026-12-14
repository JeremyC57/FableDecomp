// Leaf: ?FindByKey@CVtable_012b3860@@UAEPAVCUnprovenListItem_012b3a38@@PBX@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk list slot 17 of the sound event set at 012b3860.
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE
#define FABLE_RETAIL_LIBPK_EVENT_LISTS_PASS33
#include "libpk/CSoundEventSet.h"

CUnprovenListItem_012b3a38* CVtable_012b3860::FindByKey(const void* key)
{
    return static_cast<CUnprovenListItem_012b3a38*>(m_pImpl->FindByKey(this, key));
}
