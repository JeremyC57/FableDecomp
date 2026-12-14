// Leaf: ?TransferAllFrom@CVtable_012b3ba8@@UAEXPAV?$PKCTRList@VCUnprovenListItem_012b3a38@@@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk list slot 16 of the sound event set at 012b3ba8.
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE
#define FABLE_RETAIL_LIBPK_EVENT_LISTS_PASS33
#include "libpk/CSoundEventSet.h"

void CVtable_012b3ba8::TransferAllFrom(PKCTRList<CUnprovenListItem_012b3a38>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CUnprovenListItem_012b3a38* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
