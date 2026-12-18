// Leaf: ?TransferAllFrom@CGroupRegistry@@UAEXPAV?$PKCTRList@UCDriverGroup@@@@@Z
// Retail 0x00C0F9D0. Slot 16 at 012b23f0 reserves the combined count and moves each item through list slots 11, 8 and 9. Slots 10 to 15 match 012b2308. CScriptHost 00c0edf0 installs this registry at +0x74. FindGroup 00c0e950 queries by number and CreateGroup 00c0e8e0 creates a CDriverGroup through 00c1e6d0.
#include "libpk/PKCTRList.h"
struct CDriverGroup;

class CGroupRegistry : public PKCTRList<CDriverGroup> {
public:
    virtual void TransferAllFrom(PKCTRList<CDriverGroup>* source);
};

void CGroupRegistry::TransferAllFrom(PKCTRList<CDriverGroup>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CDriverGroup* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
