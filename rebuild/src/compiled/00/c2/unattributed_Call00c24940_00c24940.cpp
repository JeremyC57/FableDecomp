// Leaf: ?ForEach@?$PKCTRList@UCSoundEventEntry@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C24940. Slot 10 at 012b3b58 and 012b3d60 wraps the typed visitor and passes it to implementation slot 13. FindEntry 00c21eb0 gets the first CSoundEventEntry at set +0x228 and compares its +0x1c key against the supplied limit. Constructor 00c222d0 builds the queue.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CSoundEventEntry;

template<> void PKCTRList<CSoundEventEntry>::ForEach(void* visitor)
{
    PKCTRItemAdapter<CSoundEventEntry> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
