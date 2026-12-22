// Leaf: ?ForEach@?$PKCTRList@VCAmbientTrigger@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C47830. Slot 10 at 012b7f88 wraps the visitor in a stack adapter and calls implementation slot 13, the ForEach pair in libpk/PKCTRList.h. 00c47340 creates this list at source +8. 00c47050 constructs and schedules CAmbientTrigger records here.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

class CAmbientTrigger;

template<> void PKCTRList<CAmbientTrigger>::ForEach(void* visitor)
{
    PKCTRItemAdapter<CAmbientTrigger> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
