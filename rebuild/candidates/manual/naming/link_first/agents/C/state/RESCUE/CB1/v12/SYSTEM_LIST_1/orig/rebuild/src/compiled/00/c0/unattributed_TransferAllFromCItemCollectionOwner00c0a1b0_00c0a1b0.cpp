// Leaf: ?TransferAllFrom@CSoundSystemList@@UAEXPAV?$PKCTRList@VCStreamSoundBank@@@@@Z
// Retail 0x00C0A1B0. Slot 16 at 012b1c98 reserves the combined count and moves each item through list slots 11, 8 and 9. Slots 10 to 15 match 012b1c00. CSoundSystem 00c094a0 installs the registry at +4. The bank constructor 00c0edf0 adds this CStreamSoundBank to its owner at +4 through slot 9.
#include "libpk/PKCTRList.h"
class CStreamSoundBank;

class CSoundSystemList : public PKCTRList<CStreamSoundBank> {
public:
    virtual void TransferAllFrom(PKCTRList<CStreamSoundBank>* source);
};

void CSoundSystemList::TransferAllFrom(PKCTRList<CStreamSoundBank>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CStreamSoundBank* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
