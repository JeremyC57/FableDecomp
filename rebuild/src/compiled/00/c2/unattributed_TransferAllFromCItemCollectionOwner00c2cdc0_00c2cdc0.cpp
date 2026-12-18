// Leaf: ?TransferAllFrom@CEventContainer@@UAEXPAV?$PKCTRList@UCEvent@@@@@Z
// Retail 0x00C2CDC0. Slot 16 at 012b4670 reserves the combined count, then drains the source through slots 11 and 8, adding each item through slot 9. CEventScript.h models this event list at +8. The constructor at 00c2cbd0 initializes its tree and 00c2cd90 destroys the typed base.
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_OWNER_MEMBER
#include "libpk/CEventScript.h"

void CEventContainer::TransferAllFrom(PKCTRList<CEvent>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CEvent* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
