// Leaf: ?TransferAllFrom@CVtable_012b7ce8@@UAEXPAV?$PKCTRList@VCUnprovenListItem_012b4190@@@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk list slot 16 of the ambient emitter at 012b7ce8.
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_AMBIENT_LISTS_PASS33
#include "libpk/PKCTRRedblackTree.h"

void CVtable_012b7ce8::TransferAllFrom(PKCTRList<CUnprovenListItem_012b4190>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CUnprovenListItem_012b4190* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
