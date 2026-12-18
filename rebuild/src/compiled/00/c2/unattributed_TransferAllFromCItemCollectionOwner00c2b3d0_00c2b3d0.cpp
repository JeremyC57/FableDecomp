// Leaf: ?TransferAllFrom@CResourceKeyIndex@@UAEXPAV?$PKCTRList@UCResourceEntry@@@@@Z
// Retail 0x00C2B3D0. Slot 16 at 012b42b0 and 012b43d0 reserves the combined count and moves each item using list slots 11, 8 and 9. Registry constructor 00c2a8c0 installs this index at +0x68. SetEntryValue 00c2a300 looks up an entry by key here and writes its +0x160 value.
#include "libpk/PKCTRList.h"
struct CResourceEntry;

class CResourceKeyIndex : public PKCTRList<CResourceEntry> {
public:
    virtual void TransferAllFrom(PKCTRList<CResourceEntry>* source);
};

void CResourceKeyIndex::TransferAllFrom(PKCTRList<CResourceEntry>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CResourceEntry* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
