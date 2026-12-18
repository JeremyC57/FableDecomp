// Leaf: ?TransferAllFrom@CAmbientEventList@@UAEXPAV?$PKCTRList@VCAmbientEvent@@@@@Z
// Retail 0x00C452F0. Slot 16 at 012b7ca0 reserves the combined count, drains the source through slots 11 and 8 and adds each item through slot 9. 00c44eb0 builds this list at emitter +0x20 via 00c45660. 00c44ce0 models pending CAmbientEvent records here.
#include "libpk/PKCTRList.h"
class CAmbientEvent;

class CAmbientEventList : public PKCTRList<CAmbientEvent> {
public:
    virtual int IsLess(const void* first, const void* second) const;
    virtual void TransferAllFrom(PKCTRList<CAmbientEvent>* source);
};

void CAmbientEventList::TransferAllFrom(PKCTRList<CAmbientEvent>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CAmbientEvent* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
