// Leaf: ?ForEach@?$PKCTRList@VCEventScript@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C15450. Slot 10 at 012b2888 and 012b29b0 passes stack visitor 012b28d0 to slot 13 of the implementation at +4. PKCDeferredBank 00c14f90 places this registry at +0x10. 00c2cbd0 inserts the script there through slot 9, as CEventScript.h models.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

class CEventScript;

template<> void PKCTRList<CEventScript>::ForEach(void* visitor)
{
    PKCTRItemAdapter<CEventScript> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
