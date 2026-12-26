// PKCTRList<CSoundAtmos>::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of libpk's typed list front over CSoundAtmos (vtable 0x012B2888 slot 4): runs ~PKCTRList<CSoundAtmos> (0x00C15160) and frees the object when bit 0 of the flags is set
// Leaf: ??_G?$PKCTRList@VCSoundAtmos@@@@UAEPAXI@Z
// Naming (kit C_EVENT_LISTS_1, 2026-12-26): the item class was CEventScript; the list holds the atmospheres of the system, objects of the table 0x012B46FC (libpk/CSoundAtmos.h).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C15380, 30 bytes. Default flags (no /EHsc).
// It is the deleting destructor VC7.1 generates for the shared libpk/PKCTRList.h template instance (the explicit instantiation emits the
// class's vtable and with it this function; the destructor is declared out of line (overlay FABLE_RETAIL_PKCTRLIST_DTOR), as retail calls it),
// as the landed PKCTRList<CListItem> row 0x00C09E00.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

class CSoundAtmos;              // the item type of this list instance (as the landed PKCTRList<CSoundAtmos>::GetFirst 0x00C15330)

template class PKCTRList<CSoundAtmos>;
