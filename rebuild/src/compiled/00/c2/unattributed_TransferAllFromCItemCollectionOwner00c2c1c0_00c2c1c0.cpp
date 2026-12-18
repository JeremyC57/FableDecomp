// Leaf: ?TransferAllFrom@CEmitterKeyIndex@@UAEXPAV?$PKCTRList@VCSoundEmitter@@@@@Z
// Retail 0x00C2C1C0. Slot 16 at 012b4510 reserves the combined count and moves each item through list slots 11, 8 and 9. Slots 10 to 15 match 012b44c8. Constructor 00c2bd90 builds this two-word index at +0x34. The emitter 00c37c90 registers here, and the 00c2c250 comparator reads the key at emitter +8 constructed at 00c38330. The class key follows all five siblings 00c2c050 through 00c2c090 at 012b44c8, 012b4510 and 012b4558. The type name is descriptive.
#include "libpk/PKCTRList.h"
class CSoundEmitter;

class CEmitterKeyIndex : public PKCTRList<CSoundEmitter> {
public:
    virtual void TransferAllFrom(PKCTRList<CSoundEmitter>* source);
};

void CEmitterKeyIndex::TransferAllFrom(PKCTRList<CSoundEmitter>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CSoundEmitter* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
