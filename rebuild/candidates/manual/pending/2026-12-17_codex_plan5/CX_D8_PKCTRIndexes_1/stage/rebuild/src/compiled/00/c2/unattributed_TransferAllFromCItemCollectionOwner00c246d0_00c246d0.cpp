// Leaf: ?TransferAllFrom@CListeningEventList@@UAEXPAV?$PKCTRList@UCSoundEvent@@@@@Z
// Retail 0x00C246D0. Slot 16 at 012b3b10 and 012b3d18 reserves the combined count and moves each item using list slots 11, 8 and 9. CSoundEventSet.h places ListeningEvents at +0x1c8. Initialise 00c21c20 adds the event there, with CSampleRef at +0x18 compared by 00c24760.
#include "libpk/PKCTRList.h"
struct CSoundEvent;

class CListeningEventList : public PKCTRList<CSoundEvent> {
public:
    virtual void TransferAllFrom(PKCTRList<CSoundEvent>* source);
};

void CListeningEventList::TransferAllFrom(PKCTRList<CSoundEvent>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CSoundEvent* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
