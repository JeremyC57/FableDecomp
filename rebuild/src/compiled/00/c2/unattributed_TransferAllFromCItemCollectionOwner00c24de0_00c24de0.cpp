// Leaf: ?TransferAllFrom@CSoundControlList@@UAEXPAV?$PKCTRList@VCSoundControl@@@@@Z
// Retail 0x00C24DE0. Slot 16 at 012b3c40 and 012b3f10 reserves the combined count and moves each item using list slots 11, 8 and 9. At set +0xd8, CSoundEvent 00c21c20 and CSoundEventGroup 00c29f70 insert into the same list. CSoundControl describes the shared slot getter used by the comparator 00c24e70.
#include "libpk/PKCTRList.h"
class CSoundControl;

class CSoundControlList : public PKCTRList<CSoundControl> {
public:
    virtual void TransferAllFrom(PKCTRList<CSoundControl>* source);
};

void CSoundControlList::TransferAllFrom(PKCTRList<CSoundControl>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CSoundControl* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
