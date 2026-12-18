// Leaf: ?TransferAllFrom@CEventSampleList@@UAEXPAV?$PKCTRList@UCSoundEvent@@@@@Z
// Retail 0x00C24F40. Slot 16 at 012b3c88 and 012b3f58 reserves the combined count and moves each item using list slots 11, 8 and 9. CSoundEventSet.h places WaitingForData at +0x108, built at 00c222d0. The comparator uses the sample pointer at event +0x18 and StopWaitingForData 00c20920 removes the event.
#include "libpk/PKCTRList.h"
struct CSoundEvent;

class CEventSampleList : public PKCTRList<CSoundEvent> {
public:
    virtual void TransferAllFrom(PKCTRList<CSoundEvent>* source);
};

void CEventSampleList::TransferAllFrom(PKCTRList<CSoundEvent>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CSoundEvent* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
