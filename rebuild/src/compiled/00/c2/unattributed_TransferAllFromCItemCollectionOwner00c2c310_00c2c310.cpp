// Leaf: ?TransferAllFrom@CEmitterSourceIndex@@UAEXPAV?$PKCTRList@VCSoundEmitter@@@@@Z
// Retail 0x00C2C310. Slot 16 at 012b4558 reserves the combined count and moves each item through list slots 11, 8 and 9. Slots 10 to 15 match 012b44c8. Constructor 00c2bd90 builds this source index at +4, final table 012b45e8. The emitter 00c37c90 registers here. CreateEntriesForSource 00c37c40 uses its +8 source pointer. The class key follows all five siblings 00c2c050 through 00c2c090 at 012b44c8, 012b4510 and 012b4558. The type name is descriptive.
#include "libpk/PKCTRList.h"
class CSoundEmitter;

class CEmitterSourceIndex : public PKCTRList<CSoundEmitter> {
public:
    virtual void TransferAllFrom(PKCTRList<CSoundEmitter>* source);
};

void CEmitterSourceIndex::TransferAllFrom(PKCTRList<CSoundEmitter>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CSoundEmitter* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
