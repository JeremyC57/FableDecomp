// Leaf: ?TransferAllFrom@CBufferedSampleList@@UAEXPAV?$PKCTRList@UCBufferedSample@@@@@Z
// Retail 0x00C0FC00. List slot 16 at 012b2560 reserves the combined count and moves items through GetFirst, Remove and Add. CBufferedSample constructor 00c1e110 inserts this into host +0x38 at slot 9. Host constructor 00c0edf0 sets table 012b2560 there. Comparator 00c0fc90 reads the same key at +0x28.
#include "libpk/PKCTRList.h"
struct CBufferedSample;

class CBufferedSampleList : public PKCTRList<CBufferedSample> {
public:
    virtual void TransferAllFrom(PKCTRList<CBufferedSample>* source);
};

void CBufferedSampleList::TransferAllFrom(PKCTRList<CBufferedSample>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CBufferedSample* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
