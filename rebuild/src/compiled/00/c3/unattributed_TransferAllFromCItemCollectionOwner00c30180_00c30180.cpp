// Leaf: ?TransferAllFrom@?$CBankRecordList@UCEventRecord@@@@UAEXPAV?$PKCTRList@UCEventRecord@@@@@Z
// Retail 0x00C30180. Slot 16 at 012b4b00 and 012b4bd8 reserves the combined count, then drains the source through slots 11 and 8, adding each item through slot 9. CBankData at 00c2eed0 builds the CBankRecordList<CEventRecord> in CBankProcessor.h at +0x20 through 00c306d0, which installs 012b4bd8. AddEvent 00c2e8d0 reads its leading criteria CString, compared through 00c0bce0.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_CSTRING_BUILDERS
#include "libpk/CBankProcessor.h"

template<>
void CBankRecordList<CEventRecord>::TransferAllFrom(PKCTRList<CEventRecord>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CEventRecord* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
