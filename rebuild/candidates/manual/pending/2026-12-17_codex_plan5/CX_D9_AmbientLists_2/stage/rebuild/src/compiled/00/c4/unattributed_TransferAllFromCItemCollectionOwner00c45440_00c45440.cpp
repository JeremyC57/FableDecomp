// Leaf: ?TransferAllFrom@CAmbientSoundList@@UAEXPAV?$PKCTRList@UCSoundResource@@@@@Z
// Retail 0x00C45440. Slot 16 at 012b7ce8 reserves the combined count, drains the source through slots 11 and 8 and adds each item through slot 9. 00c44eb0 installs this table at emitter +0x50. 00c44ce0 adds CSoundResource pointers returned by the bank.
#include "libpk/PKCTRList.h"
struct CSoundResource;

class CAmbientSoundList : public PKCTRList<CSoundResource> {
public:
    virtual int IsKeyEqual(const void* key, const void* item) const;
    virtual int IsKeyLess(const void* key, const void* item) const;
    virtual void TransferAllFrom(PKCTRList<CSoundResource>* source);
};

void CAmbientSoundList::TransferAllFrom(PKCTRList<CSoundResource>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CSoundResource* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
