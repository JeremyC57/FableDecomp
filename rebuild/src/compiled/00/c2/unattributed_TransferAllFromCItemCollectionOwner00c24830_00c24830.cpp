// Leaf: ?TransferAllFrom@CSoundEventEntryQueue@@UAEXPAV?$PKCTRList@UCSoundEventEntry@@@@@Z
// Retail 0x00C24830. Slot 16 at 012b3b58 and 012b3d60 reserves the combined count and moves each item using list slots 11, 8 and 9. FindEntry 00c21eb0 gets the first CSoundEventEntry at set +0x228 and compares its +0x1c key against the supplied limit. Constructor 00c222d0 builds the queue.
#include "libpk/PKCTRList.h"
struct CSoundEventEntry;

class CSoundEventEntryQueue : public PKCTRList<CSoundEventEntry> {
public:
    virtual void TransferAllFrom(PKCTRList<CSoundEventEntry>* source);
};

void CSoundEventEntryQueue::TransferAllFrom(PKCTRList<CSoundEventEntry>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CSoundEventEntry* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
