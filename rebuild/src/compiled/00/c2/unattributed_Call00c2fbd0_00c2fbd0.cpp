// Leaf: ?ForEach@?$PKCTRList@USDriverRecord@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C2FBD0. Slot 10 at 012b49d8 and 012b4b90 passes stack visitor 012b4a60 to slot 13 of the implementation at +4. CBankProcessor.h types the driver record list at +0x10. 00c2eed0 constructs it through 00c305e0. The constructor and destructor 00c30640 install 012b4b90.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct SDriverRecord;

template<> void PKCTRList<SDriverRecord>::ForEach(void* visitor)
{
    PKCTRItemAdapter<SDriverRecord> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
