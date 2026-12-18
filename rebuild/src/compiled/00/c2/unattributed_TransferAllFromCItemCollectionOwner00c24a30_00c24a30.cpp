// Leaf: ?TransferAllFrom@CCachedBufferList@@UAEXPAV?$PKCTRList@UCStreamBuffer@@@@@Z
// Retail 0x00C24A30. Slot 16 at 012b3ba8 and 012b3da8 reserves the combined count and moves each item using list slots 11, 8 and 9. CSoundEventSet.h models CachedBuffers at +0x258. Constructor 00c222d0 installs this list there and CStreamBuffer::Release 00c26390 removes the buffer.
#include "libpk/PKCTRList.h"
struct CStreamBuffer;

class CCachedBufferList : public PKCTRList<CStreamBuffer> {
public:
    virtual void TransferAllFrom(PKCTRList<CStreamBuffer>* source);
};

void CCachedBufferList::TransferAllFrom(PKCTRList<CStreamBuffer>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CStreamBuffer* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
