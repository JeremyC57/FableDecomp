// Leaf: ?TransferAllFrom@CAmbientTriggerList@@UAEXPAV?$PKCTRList@VCAmbientTrigger@@@@@Z
// Retail 0x00C479A0. Slot 16 at 012b7f88 reserves the combined count, drains the source through slots 11 and 8 and adds each item through slot 9. 00c47340 creates this list at source +8. 00c47050 constructs and schedules CAmbientTrigger records here.
#include "libpk/PKCTRList.h"
class CAmbientTrigger;

class CAmbientTriggerList : public PKCTRList<CAmbientTrigger> {
public:
    virtual int IsLess(const void* first, const void* second) const;
    virtual void TransferAllFrom(PKCTRList<CAmbientTrigger>* source);
};

void CAmbientTriggerList::TransferAllFrom(PKCTRList<CAmbientTrigger>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CAmbientTrigger* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
