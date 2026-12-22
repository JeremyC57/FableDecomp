// Leaf: ?ForEach@?$PKCTRList@UCEventRecord@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C2FE20. Slot 10 at 012b4a18 and 012b4bd8 passes stack visitor 012b4a68 to slot 13 of the implementation at +4. CBankProcessor.h types the event record list at +0x20. 00c2eed0 calls 00c306d0 to build it. 00c30730 destroys it. Both use 012b4bd8.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CEventRecord;

template<> void PKCTRList<CEventRecord>::ForEach(void* visitor)
{
    PKCTRItemAdapter<CEventRecord> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
