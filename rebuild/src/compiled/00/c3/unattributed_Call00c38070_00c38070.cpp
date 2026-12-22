// Leaf: ?ForEach@?$PKCTRList@VCAmbientSource@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C38070. Slot 10 at 012b5298 and 012b52e0 wraps the typed visitor and passes it to implementation slot 13. Emitter constructor 00c37c90 installs 012b5328 at +0x28. CreateEntry 00c37990 creates the 0x68-byte object at 00c47340 and registers it here. The constructor starts CAmbientSource::CreateTriggers at 00c47050.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

class CAmbientSource;

template<> void PKCTRList<CAmbientSource>::ForEach(void* visitor)
{
    PKCTRItemAdapter<CAmbientSource> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
