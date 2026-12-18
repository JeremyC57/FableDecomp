// Leaf: ?TransferAllFrom@CSoundSystemList@@UAEXPAV?$PKCTRList@VCScriptHost@@@@@Z
// Retail 0x00C0A1B0. Slot 16 at 012b1c98 reserves the combined count and moves each item through list slots 11, 8 and 9. Slots 10 to 15 match 012b1c00. CSoundSystem 00c094a0 installs the registry at +4. The bank constructor 00c0edf0 adds this CScriptHost to its owner at +4 through slot 9.
#include "libpk/PKCTRList.h"
class CScriptHost;

class CSoundSystemList : public PKCTRList<CScriptHost> {
public:
    virtual void TransferAllFrom(PKCTRList<CScriptHost>* source);
};

void CSoundSystemList::TransferAllFrom(PKCTRList<CScriptHost>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CScriptHost* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
