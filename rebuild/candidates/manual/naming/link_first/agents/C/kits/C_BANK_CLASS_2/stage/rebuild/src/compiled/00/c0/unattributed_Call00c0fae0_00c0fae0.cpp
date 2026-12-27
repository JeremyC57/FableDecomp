// Leaf: ?ForEach@?$PKCTRList@UCDriverGroup@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C0FAE0. Slot 10 at 012b2308 and 012b23f0 wraps the typed visitor and passes it to implementation slot 13. CStreamSoundBank 00c0edf0 installs this registry at +0x74. FindGroup 00c0e950 queries by number and CreateGroup 00c0e8e0 creates a CDriverGroup through 00c1e6d0.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CDriverGroup;

template<> void PKCTRList<CDriverGroup>::ForEach(void* visitor)
{
    PKCTRItemAdapter<CDriverGroup> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
