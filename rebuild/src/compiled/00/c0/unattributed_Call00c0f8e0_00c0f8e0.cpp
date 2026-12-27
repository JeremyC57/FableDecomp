// Leaf: ?ForEach@?$PKCTRList@UCDeferredTrigger@@@@UAEXPAX@Z
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the item class was CQueuedEvent; the record holds key, offset and size, and slot 4 of the bank (LHA::CBank::GetDeferredTriggerParams) looks it up.
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C0F8E0. Slot 10 at 012b22c8 and 012b23a0 wraps the typed visitor and passes it to implementation slot 13. CStreamSoundBank 00c0edf0 installs this list at +0x60. AddDeferredTrigger 00c0e9e0 adds 12-byte CDeferredTrigger records, and its slot 4 00c0e6b0 retrieves one by key.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CDeferredTrigger;

template<> void PKCTRList<CDeferredTrigger>::ForEach(void* visitor)
{
    PKCTRItemAdapter<CDeferredTrigger> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
