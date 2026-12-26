// Leaf: ?ForEach@?$PKCTRList@VCSoundAtmosChannel@@@@UAEXPAX@Z
// Naming (kit C_EVENT_LISTS_1, 2026-12-26): the item class was CEvent; the list holds the channels of an atmosphere or of the system, objects of the table 0x012B53B0 (libpk/CSoundAtmos.h).
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C153A0. Slot 10 at 012b2848 and 012b4670 passes stack visitor 012b28c8 to slot 13 of the implementation at +4. libpk/CSoundAtmos.h types the list at +8 of CSoundAtmos. 00c2cbd0 builds it, 00c2d030 destroys it and 00c2cd90 is its typed base destructor.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

class CSoundAtmosChannel;

template<> void PKCTRList<CSoundAtmosChannel>::ForEach(void* visitor)
{
    PKCTRItemAdapter<CSoundAtmosChannel> parameter(visitor);
    m_pImpl->ForEach(&parameter);
}
