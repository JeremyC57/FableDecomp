// Leaf: ?TransferAllFrom@CGridCursorList@@UAEXPAV?$PKCTRList@UCGridCursor@@@@@Z
// Retail 0x00C2B6C0. Slot 16 at 012b4340 and 012b4460 reserves the combined count, then drains the source through slots 11 and 8, adding each item through slot 9. Constructor 00c2a8c0 installs 012b4460 at +8. The visitor 012b4178 calls CGridCursor::Update through 00c2a470. CGridCursor.h gives CellSize at +4, read by 00c2b780.
#include "libpk/PKCTRList.h"
struct CGridCursor;

class CGridCursorList : public PKCTRList<CGridCursor> {
public:
    virtual void TransferAllFrom(PKCTRList<CGridCursor>* source);
};

void CGridCursorList::TransferAllFrom(PKCTRList<CGridCursor>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CGridCursor* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
