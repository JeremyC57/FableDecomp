// Leaf: ?ForEach@?$PKCTRList@VCPooledResource@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C24320. Slot 10 at 012b3938 and 012b3ec8 passes stack visitor 012b3aac to slot 13 of the implementation at +4. CSoundEventSet constructs this list at 00c222d0. Activate 00c26560 inserts a CPooledResource, indexed by GetIndexSlot 00c26740.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

class CPooledResource;

template<> void PKCTRList<CPooledResource>::ForEach(void* visitor)
{
    PKCTRItemAdapter<CPooledResource> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
