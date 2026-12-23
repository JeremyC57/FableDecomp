// PKCTRList<CItem>::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of libpk's typed list front over CItem (vtable 0x012B1BC0 slot 4): runs ~PKCTRList<CItem> (0x00C098B0) and frees the object when bit 0 of the flags is set
// Leaf: ??_G?$PKCTRList@UCItem@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C09E00, 30 bytes. Default flags (no /EHsc).
// It is the deleting destructor VC7.1 generates for the shared libpk/PKCTRList.h template instance (the explicit instantiation emits the
// class's vtable and with it this function; the destructor is declared out of line (overlay FABLE_RETAIL_PKCTRLIST_DTOR), as retail calls it).
// Naming (kit NE3_ITEM_LISTS_1, 2026-12-23): the item type was CListItem, a second model of CItem (libpk/CItem.h).
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct CItem;                              // the item type of this list instance (as the landed forwarders 0x00C09C40 .. 0x00C09C80)

template class PKCTRList<CItem>;
