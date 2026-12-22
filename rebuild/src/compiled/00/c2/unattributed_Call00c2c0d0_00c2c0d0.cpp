// Leaf: ?ForEach@?$PKCTRList@VCSoundEmitter@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C2C0D0. Slot 10 at 012b44c8 and 012b4510 wraps the typed visitor and passes it to implementation slot 13. Constructor 00c2bd90 builds this two-word index at +0x34. The emitter 00c37c90 registers here, and the 00c2c250 comparator reads the key at emitter +8 constructed at 00c38330. The class key follows all five siblings 00c2c050 through 00c2c090 at 012b44c8, 012b4510 and 012b4558. The type name is descriptive.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

class CSoundEmitter;

template<> void PKCTRList<CSoundEmitter>::ForEach(void* visitor)
{
    PKCTRItemAdapter<CSoundEmitter> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
