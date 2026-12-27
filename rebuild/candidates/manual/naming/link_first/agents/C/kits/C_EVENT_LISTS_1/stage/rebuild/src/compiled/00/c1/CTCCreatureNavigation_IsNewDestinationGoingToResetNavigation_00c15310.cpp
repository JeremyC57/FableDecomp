// PKCTRList<CSoundAtmos>::Add -- the list forwards to its container implementation (+4): container slot 5 (+0x14), the list itself first
// Leaf: ?Add@?$PKCTRList@VCSoundAtmos@@@@UAEXPAVCSoundAtmos@@@Z
// Naming (kit C_EVENT_LISTS_1, 2026-12-26): the item class was CEventScript; the list holds the atmospheres of the system, objects of the table 0x012B46FC (libpk/CSoundAtmos.h).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C15310.
// Identity (descriptive; libpk has no PDB or RTTI): slot 9 of PKCTRList<CSoundAtmos>'s abstract vtable 0x012B2888 (stored by its
//   constructor 0x00C15290; slot 4 its deleting destructor 0x00C15380, slot 11 the landed GetFirst 0x00C15330). The member is the libpk/PKCTRList.h slot-9 forwarder (slot map
//   there); body as the landed PKCTRList<CListItem> instance of the same member. Was a shared stand-in.
#include "libpk/PKCTRList.h"

class CSoundAtmos;              // the item type of this list instance (as the landed PKCTRList<CSoundAtmos>::GetFirst 0x00C15330)

template<class T> void PKCTRList<T>::Add(T* item)
{
    m_pImpl->Add(this, item);
}

template void PKCTRList<CSoundAtmos>::Add(CSoundAtmos* item);
