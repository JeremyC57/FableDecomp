// Leaf: ?ForEach@?$PKCTRList@UCBufferedSample@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C0F4E0. List slot 10 passes stack visitor 012b2348 to implementation slot 13. CBufferedSample constructor 00c1e110 inserts this into host +0x38 at slot 9. Host constructor 00c0edf0 sets table 012b2560 there. Comparator 00c0fc90 reads the same key at +0x28.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CBufferedSample;

template<> void PKCTRList<CBufferedSample>::ForEach(void* visitor)
{
    PKCTRItemAdapter<CBufferedSample> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
