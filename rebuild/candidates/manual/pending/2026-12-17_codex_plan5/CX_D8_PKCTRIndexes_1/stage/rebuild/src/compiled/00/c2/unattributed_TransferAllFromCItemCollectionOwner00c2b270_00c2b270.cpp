// Leaf: ?TransferAllFrom@CResourceSoundList@@UAEXPAV?$PKCTRList@UCSoundResource@@@@@Z
// Retail 0x00C2B270. Slot 16 at 012b4268 and 012b4388 reserves the combined count and moves each item using list slots 11, 8 and 9. Registry constructor 00c2a8c0 installs the table at +0x38. Slots 10 to 15 match 012b7ce8, used at 00c44ce0 for CSoundResource pointers returned by the bank.
#include "libpk/PKCTRList.h"
struct CSoundResource;

class CResourceSoundList : public PKCTRList<CSoundResource> {
public:
    virtual void TransferAllFrom(PKCTRList<CSoundResource>* source);
};

void CResourceSoundList::TransferAllFrom(PKCTRList<CSoundResource>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CSoundResource* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
