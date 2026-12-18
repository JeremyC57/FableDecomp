// Leaf: ?TransferAllFrom@CEventPriorityList@@UAEXPAV?$PKCTRList@UCSoundEvent@@@@@Z
// Retail 0x00C24570. Slot 16 at 012b3ac8 and 012b3cd0 reserves the combined count and moves each item using list slots 11, 8 and 9. CSoundEventSet 00c222d0 uses this list for three event queues. Initialise 00c21c20 adds the event to +0x198. Slot 1 orders the Priority at event +0x14.
#include "libpk/PKCTRList.h"
struct CSoundEvent;

class CEventPriorityList : public PKCTRList<CSoundEvent> {
public:
    virtual void TransferAllFrom(PKCTRList<CSoundEvent>* source);
};

void CEventPriorityList::TransferAllFrom(PKCTRList<CSoundEvent>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CSoundEvent* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
