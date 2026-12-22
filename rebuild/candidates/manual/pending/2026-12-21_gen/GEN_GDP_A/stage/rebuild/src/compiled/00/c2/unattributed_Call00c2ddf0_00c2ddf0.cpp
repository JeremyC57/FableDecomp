// Leaf: ?ForEach@?$PKCTRList@UCSegment@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C2DDF0. Slot 10 at 012b4740 and 012b47d0 passes stack visitor 012b4780 to slot 13 of the implementation at +4. CSegmentFile.h models the concrete list constructed by 00c2dfe0. Deleting destructor 00c2dfc0 calls the CSegment specialization at 00c2dde0.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CSegment;

template<> void PKCTRList<CSegment>::ForEach(void* visitor)
{
    PKCTRItemAdapter<CSegment> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
