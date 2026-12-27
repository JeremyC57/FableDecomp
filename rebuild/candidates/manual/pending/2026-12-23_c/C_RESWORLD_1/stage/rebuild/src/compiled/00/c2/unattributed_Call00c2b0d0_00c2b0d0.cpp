// PKCTRList<CResourceWorld>::ForEach -- wraps the visitor in an item adapter (table 0x012B4258) and passes it to slot 13 of the container at +4
// Leaf: ?ForEach@?$PKCTRList@UCResourceWorld@@@@UAEXPAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C2B0D0. Slot 10 at 012b41d0 and 012b51f0 passes stack visitor 012b4258 to slot 13 of the implementation at +4. CResourceMap 00c372c0 owns this list at +0x10. Entry construction 00c364a0 registers the entry, and CResourceRegistry::ReleaseEntry 00c2a5c0 checks the surviving count.
// Naming (kit C_RESWORLD_1, 2026-12-26): the self was ?ForEach@?$PKCTRList@UCResourceEntry@@@@UAEXPAX@Z; the lists over this table hold CResourceWorld (libpk/CResourceLists.h).
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CResourceWorld;

template<> void PKCTRList<CResourceWorld>::ForEach(void* visitor)
{
    PKCTRItemAdapter<CResourceWorld> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
