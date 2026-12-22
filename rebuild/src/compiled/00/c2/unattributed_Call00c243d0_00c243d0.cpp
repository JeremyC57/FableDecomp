// Leaf: ?ForEach@?$PKCTRList@VCSoundControl@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C243D0. Slot 10 at 012b3978 and 012b3f10 passes stack visitor 012b3ab4 to slot 13 of the implementation at +4. CSoundEventSet.h places this table at +0xd8. CSoundEvent 00c21c20 and CSoundEventGroup 00c29f70 both use that index. CSoundControl describes their shared slot getter.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

class CSoundControl;

template<> void PKCTRList<CSoundControl>::ForEach(void* visitor)
{
    PKCTRItemAdapter<CSoundControl> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
