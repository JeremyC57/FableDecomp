// Leaf: ?TransferAllFrom@CAllocationRegistry@@UAEXPAV?$PKCTRList@VCAmbientEmitter@@@@@Z
// Retail 0x00C36980. Slot 16 at 012b5138 reserves the combined count and moves each item through list slots 11, 8 and 9. Slots 10 to 15 match 012b50f0. Resource entry constructor 00c364a0 installs 012b5180 at +0x14. Its destructor 00c36590 releases the entries through FreeAllocation 00c36290, which queries this list and deletes a CAmbientEmitter.
#include "libpk/PKCTRList.h"
class CAmbientEmitter;

class CAllocationRegistry : public PKCTRList<CAmbientEmitter> {
public:
    virtual void TransferAllFrom(PKCTRList<CAmbientEmitter>* source);
};

void CAllocationRegistry::TransferAllFrom(PKCTRList<CAmbientEmitter>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CAmbientEmitter* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
