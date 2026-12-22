// Leaf: ?ForEach@?$PKCTRList@USSampleHeader@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C2F980. Slot 10 at 012b4998 and 012b4b48 passes stack visitor 012b4a58 to slot 13 of the implementation at +4. CBankProcessor.h types the bank at +0 as a sample header list. 00c2eed0 calls its constructor 00c304f0. That constructor and destructor 00c30550 install 012b4b48.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct SSampleHeader;

template<> void PKCTRList<SSampleHeader>::ForEach(void* visitor)
{
    PKCTRItemAdapter<SSampleHeader> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
