// Leaf: ?TransferAllFrom@CResourceOwnerIndex@@UAEXPAV?$PKCTRList@UCResourceEntry@@@@@Z
// Retail 0x00C2B530. Slot 16 at 012b42f8 and 012b4418 reserves the combined count and moves each item using list slots 11, 8 and 9. Registry constructor 00c2a8c0 installs this index at +0x98. ReleaseOwnerEntries 00c2a640 repeatedly finds and releases the entries for one owner.
#include "libpk/PKCTRList.h"
struct CResourceEntry;

class CResourceOwnerIndex : public PKCTRList<CResourceEntry> {
public:
    virtual void TransferAllFrom(PKCTRList<CResourceEntry>* source);
};

void CResourceOwnerIndex::TransferAllFrom(PKCTRList<CResourceEntry>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CResourceEntry* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
