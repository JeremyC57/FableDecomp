// Leaf: ?TransferAllFrom@CEventList@@UAEXPAV?$PKCTRList@UCQueuedEvent@@@@@Z
// Retail 0x00C0F7D0. Slot 16 at 012b23a0 reserves the combined count and moves each item through list slots 11, 8 and 9. Slots 10 to 15 match 012b22c8. CScriptHost 00c0edf0 installs this list at +0x60. QueueEvent 00c0e9e0 adds 12-byte CQueuedEvent records, and GetQueuedEvent 00c0e6b0 retrieves one by type.
#include "libpk/PKCTRList.h"
struct CQueuedEvent;

class CEventList : public PKCTRList<CQueuedEvent> {
public:
    virtual void TransferAllFrom(PKCTRList<CQueuedEvent>* source);
};

void CEventList::TransferAllFrom(PKCTRList<CQueuedEvent>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CQueuedEvent* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
