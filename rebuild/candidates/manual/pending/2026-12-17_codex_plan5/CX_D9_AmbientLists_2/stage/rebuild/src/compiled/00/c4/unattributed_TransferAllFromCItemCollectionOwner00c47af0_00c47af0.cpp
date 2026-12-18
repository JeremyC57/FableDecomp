// Leaf: ?TransferAllFrom@CAmbientChannelList@@UAEXPAV?$PKCTRList@VCAmbientChannel@@@@@Z
// Retail 0x00C47AF0. Slot 16 at 012b7fd0 reserves the combined count, drains the source through slots 11 and 8 and adds each item through slot 9. 00c47340 creates this list at source +0x38. 00c470e0 adds CAmbientChannel records here.
#include "libpk/PKCTRList.h"
class CAmbientChannel;

class CAmbientChannelList : public PKCTRList<CAmbientChannel> {
public:
    virtual int IsKeyEqual(const void* key, const void* item) const;
    virtual int IsKeyLess(const void* key, const void* item) const;
    virtual void TransferAllFrom(PKCTRList<CAmbientChannel>* source);
};

void CAmbientChannelList::TransferAllFrom(PKCTRList<CAmbientChannel>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CAmbientChannel* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
