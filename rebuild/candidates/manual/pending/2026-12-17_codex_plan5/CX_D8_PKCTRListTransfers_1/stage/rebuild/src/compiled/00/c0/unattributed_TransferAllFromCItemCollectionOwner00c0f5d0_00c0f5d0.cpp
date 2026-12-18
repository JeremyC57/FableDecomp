// Leaf: ?TransferAllFrom@CDriverList@@UAEXPAV?$PKCTRList@UCDriver@@@@@Z
// Retail 0x00C0F5D0. Slot 16 at 012b2350 reserves the combined count, then drains the source through slots 11 and 8, adding each item through slot 9. CScriptHost.h places this driver list at +0x50. Construction at 00c0edf0 and removal at 00c0eaf0 agree with CDriver slot 11 at 00c0f220.
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_SCRIPT_HOST_PLAY_STRUCT_PASS33
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include "libpk/CScriptHost.h"

void CDriverList::TransferAllFrom(PKCTRList<CDriver>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CDriver* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
