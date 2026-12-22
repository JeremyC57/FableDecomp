// Leaf: ?ForEach@?$PKCTRList@VCAmbientEvent@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C45220. Slot 10 at 012b7ca0 wraps the visitor in a stack adapter and calls implementation slot 13, the ForEach pair in libpk/PKCTRList.h. 00c44eb0 builds this list at emitter +0x20 via 00c45660. 00c44ce0 models pending CAmbientEvent records here.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

class CAmbientEvent;

template<> void PKCTRList<CAmbientEvent>::ForEach(void* visitor)
{
    PKCTRItemAdapter<CAmbientEvent> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
