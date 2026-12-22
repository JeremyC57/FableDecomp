// Leaf: ?ForEach@?$PKCTRList@UCSoundEvent@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C24480. Slot 10 at 012b3ac8 and 012b3cd0 wraps the typed visitor and passes it to implementation slot 13. CSoundEventSet 00c222d0 uses this list for three event queues. Initialise 00c21c20 adds the event to +0x198. Slot 1 orders the Priority at event +0x14.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CSoundEvent;

template<> void PKCTRList<CSoundEvent>::ForEach(void* visitor)
{
    PKCTRItemAdapter<CSoundEvent> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
