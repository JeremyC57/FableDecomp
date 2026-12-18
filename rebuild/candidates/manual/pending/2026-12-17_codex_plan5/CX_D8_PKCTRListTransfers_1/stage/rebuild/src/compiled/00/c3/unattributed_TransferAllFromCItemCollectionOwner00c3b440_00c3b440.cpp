// Leaf: ?TransferAllFrom@CSampleIndexMap@@UAEXPAV?$PKCTRList@USSampleIndexNode@@@@@Z
// Retail 0x00C3B440. Slot 16 at 012b5608 and 012b5650 reserves the combined count, then drains the source through slots 11 and 8, adding each item through slot 9. CBankProcessor.h models the map at +0x3c built by 00c3b180. Add at 00c3b0e0 inserts the sample pointer and index constructed by 00c3b0c0.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_CSAMPLEINDEXMAP_ADD
#define FABLE_RETAIL_CSTRING_BUILDERS
#include "libpk/CBankProcessor.h"

void CSampleIndexMap::TransferAllFrom(PKCTRList<SSampleIndexNode>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (SSampleIndexNode* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
