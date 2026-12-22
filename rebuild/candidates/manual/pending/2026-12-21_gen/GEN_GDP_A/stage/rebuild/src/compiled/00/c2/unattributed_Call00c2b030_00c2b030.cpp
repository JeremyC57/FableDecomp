// Leaf: ?ForEach@?$PKCTRList@UCSoundResource@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C2B030. Slot 10 at 012b4190 and 012b7ce8 passes stack visitor 012b4250 to slot 13 of the implementation at +4. CAmbientEmitter 00c44eb0 installs the table at +0x50. AcquireSounds 00c44ce0 adds CSoundResource pointers from the bank.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CSoundResource;

template<> void PKCTRList<CSoundResource>::ForEach(void* visitor)
{
    PKCTRItemAdapter<CSoundResource> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
