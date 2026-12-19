// PKCTRList<CEvent>::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of libpk's typed list front over CEvent (vtable 0x012B2848 slot 4): runs ~PKCTRList<CEvent> (0x00C15150) and frees the object when bit 0 of the flags is set
// Leaf: ??_G?$PKCTRList@UCEvent@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C15270, 30 bytes. Default flags (no /EHsc).
// It is the deleting destructor VC7.1 generates for the shared libpk/PKCTRList.h template instance (the explicit instantiation emits the
// class's vtable and with it this function; the destructor is declared out of line (overlay FABLE_RETAIL_PKCTRLIST_DTOR), as retail calls it),
// as the landed PKCTRList<CListItem> row 0x00C09E00.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct CEvent;                   // the item type of this list instance (as the landed PKCTRList<CEvent>::GetFirst 0x00C15220)

template class PKCTRList<CEvent>;
