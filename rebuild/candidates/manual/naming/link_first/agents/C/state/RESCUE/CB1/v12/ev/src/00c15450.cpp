// Leaf: ?ForEach@?$PKCTRList@VCSoundAtmos@@@@UAEXPAX@Z
// Naming (kit C_EVENT_LISTS_1, 2026-12-26): the item class was CEventScript; the list holds the atmospheres of the system, objects of the table 0x012B46FC (libpk/CSoundAtmos.h).
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C15450. Slot 10 at 012b2888 and 012b29b0 passes stack visitor 012b28d0 to slot 13 of the implementation at +4. PKCDeferredBank 00c14f90 places this registry at +0x10. 00c2cbd0 inserts the script there through slot 9, as CSoundAtmos.h models.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

class CSoundAtmos;

template<> void PKCTRList<CSoundAtmos>::ForEach(void* visitor)
{
    PKCTRItemAdapter<CSoundAtmos> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
