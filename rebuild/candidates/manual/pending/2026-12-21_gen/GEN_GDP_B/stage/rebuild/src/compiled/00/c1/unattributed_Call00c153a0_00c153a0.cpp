// Leaf: ?ForEach@?$PKCTRList@UCEvent@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C153A0. Slot 10 at 012b2848 and 012b4670 passes stack visitor 012b28c8 to slot 13 of the implementation at +4. CEventScript.h types the +8 event container. 00c2cbd0 builds it, 00c2d030 destroys it and 00c2cd90 is its typed base destructor.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CEvent;

template<> void PKCTRList<CEvent>::ForEach(void* visitor)
{
    PKCTRItemAdapter<CEvent> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
