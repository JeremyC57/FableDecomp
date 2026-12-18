// Leaf: ?TransferAllFrom@CSegmentList@@UAEXPAV?$PKCTRList@UCSegment@@@@@Z
// Retail 0x00C2DEB0. Slot 16 at 012b4788 and 012b47d0 reserves the combined count, then drains the source through slots 11 and 8, adding each item through slot 9. CSegmentFile.h places Name at +8 in the 12-byte segment allocated by 00c2da20. Slot comparisons call CString::Compare at 00c0bce0 on that field.
#define FABLE_RETAIL_CSEGMENTFILE_PASS23
#include "libpk/CSegmentFile.h"

void CSegmentList::TransferAllFrom(PKCTRList<CSegment>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CSegment* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
