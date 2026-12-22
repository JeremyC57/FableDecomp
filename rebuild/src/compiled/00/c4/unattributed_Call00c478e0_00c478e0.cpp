// Leaf: ?ForEach@?$PKCTRList@VCAmbientChannel@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C478E0. Slot 10 at 012b7fd0 wraps the visitor in a stack adapter and calls implementation slot 13, the ForEach pair in libpk/PKCTRList.h. 00c47340 creates this list at source +0x38. 00c470e0 adds CAmbientChannel records here.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

class CAmbientChannel;

template<> void PKCTRList<CAmbientChannel>::ForEach(void* visitor)
{
    PKCTRItemAdapter<CAmbientChannel> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
