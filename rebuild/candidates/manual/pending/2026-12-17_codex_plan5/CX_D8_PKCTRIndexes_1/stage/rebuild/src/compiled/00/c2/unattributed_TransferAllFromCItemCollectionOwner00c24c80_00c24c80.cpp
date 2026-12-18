// Leaf: ?TransferAllFrom@CPooledResourceList@@UAEXPAV?$PKCTRList@VCPooledResource@@@@@Z
// Retail 0x00C24C80. Slot 16 at 012b3bf8 and 012b3ec8 reserves the combined count and moves each item using list slots 11, 8 and 9. CSoundEventSet.h types the first list as PKCTRList<CPooledResource>. Activate 00c26560 inserts into it, with GetIndexSlot 00c26740 supplying the key.
#include "libpk/PKCTRList.h"
class CPooledResource;

class CPooledResourceList : public PKCTRList<CPooledResource> {
public:
    virtual void TransferAllFrom(PKCTRList<CPooledResource>* source);
};

void CPooledResourceList::TransferAllFrom(PKCTRList<CPooledResource>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CPooledResource* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
