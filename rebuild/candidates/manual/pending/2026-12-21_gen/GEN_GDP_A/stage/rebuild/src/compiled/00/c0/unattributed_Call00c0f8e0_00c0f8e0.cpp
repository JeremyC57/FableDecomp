// Leaf: ?ForEach@?$PKCTRList@UCQueuedEvent@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C0F8E0. Slot 10 at 012b22c8 and 012b23a0 wraps the typed visitor and passes it to implementation slot 13. CScriptHost 00c0edf0 installs this list at +0x60. QueueEvent 00c0e9e0 adds 12-byte CQueuedEvent records, and GetQueuedEvent 00c0e6b0 retrieves one by type.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CQueuedEvent;

template<> void PKCTRList<CQueuedEvent>::ForEach(void* visitor)
{
    PKCTRItemAdapter<CQueuedEvent> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
