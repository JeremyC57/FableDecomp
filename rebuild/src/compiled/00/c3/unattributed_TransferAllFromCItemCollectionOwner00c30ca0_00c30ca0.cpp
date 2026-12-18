// Leaf: ?TransferAllFrom@CLoadLog@@UAEXPAV?$PKCTRList@UCLoadMessage@@@@@Z
// Retail 0x00C30CA0. Slot 16 at 012b4c78 and 012b4cc0 reserves the combined count, then drains the source through slots 11 and 8, adding each item through slot 9. CScriptHost.h models this log with validity at +0x30. Constructor 00c308f0 installs the table and 00c307e0 inserts a message with text at +4 and sequence at +8.
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#include "libpk/CScriptHost.h"

void CLoadLog::TransferAllFrom(PKCTRList<CLoadMessage>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CLoadMessage* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
