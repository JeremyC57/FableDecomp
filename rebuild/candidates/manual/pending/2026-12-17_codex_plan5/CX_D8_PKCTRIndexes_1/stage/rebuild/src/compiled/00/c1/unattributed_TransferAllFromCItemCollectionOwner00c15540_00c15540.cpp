// Leaf: ?TransferAllFrom@CEventIndex@@UAEXPAV?$PKCTRList@UCEvent@@@@@Z
// Retail 0x00C15540. Slot 16 at 012b28d8 and 012b2968 reserves the combined count and moves each item using list slots 11, 8 and 9. PKCDeferredBank 00c14e40 builds this index at +0x40. The forwarded methods in slots 11 to 15 match the CEvent table 012b2848.
#include "libpk/PKCTRList.h"
struct CEvent;

class CEventIndex : public PKCTRList<CEvent> {
public:
    virtual void TransferAllFrom(PKCTRList<CEvent>* source);
};

void CEventIndex::TransferAllFrom(PKCTRList<CEvent>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CEvent* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
