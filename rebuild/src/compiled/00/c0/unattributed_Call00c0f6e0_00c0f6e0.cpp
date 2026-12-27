// Leaf: ?ForEach@?$PKCTRList@UCDriver@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C0F6E0. Slot 10 at 012b2288 and 012b2350 passes stack visitor 012b2398 to slot 13 of the implementation at +4. CStreamSoundBank.h types the +0x50 list. Constructor 00c0edf0 installs its table and 00c0eaf0 drains drivers through GetFirst.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CDriver;

template<> void PKCTRList<CDriver>::ForEach(void* visitor)
{
    PKCTRItemAdapter<CDriver> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
