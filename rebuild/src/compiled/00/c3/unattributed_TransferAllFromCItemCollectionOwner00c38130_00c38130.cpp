// Leaf: ?TransferAllFrom@CAmbientSourceList@@UAEXPAV?$PKCTRList@VCAmbientSource@@@@@Z
// Retail 0x00C38130. Slot 16 at 012b52e0 reserves the combined count and moves each item through list slots 11, 8 and 9. Slots 10 to 15 match 012b5298. Emitter constructor 00c37c90 installs 012b5328 at +0x28. CreateEntry 00c37990 creates the 0x68-byte object at 00c47340 and registers it here. The constructor starts CAmbientSource::CreateTriggers at 00c47050.
#include "libpk/PKCTRList.h"
class CAmbientSource;

class CAmbientSourceList : public PKCTRList<CAmbientSource> {
public:
    virtual void TransferAllFrom(PKCTRList<CAmbientSource>* source);
};

void CAmbientSourceList::TransferAllFrom(PKCTRList<CAmbientSource>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CAmbientSource* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
