// Leaf: ?ForEach@?$PKCTRList@UCGridCursor@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C2B180. Slot 10 of 012b4210, 012b4340 and 012b4460. Constructor 00c2a8c0 installs the list at +8. SendState 00c2a7a0 dispatches through +8 with 012b4178. Its adapter 00c2a470 takes CGridCursor* and binds CGridCursor::Update at 00c371c0. CGridCursor.h gives the struct type and float key at +4.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CGridCursor;

template<> void PKCTRList<CGridCursor>::ForEach(void* visitor)
{
    PKCTRItemAdapter<CGridCursor> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
