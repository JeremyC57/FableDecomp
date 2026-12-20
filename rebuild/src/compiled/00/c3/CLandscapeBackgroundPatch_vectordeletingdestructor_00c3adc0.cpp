// PKCTRList<SDriverIndexNode>::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of libpk's typed list front over SDriverIndexNode (vtable 0x012B54E8 slot 4): runs ~PKCTRList<SDriverIndexNode> (0x00C3ACC0) and frees the object when bit 0 of the flags is set
// Leaf: ??_G?$PKCTRList@USDriverIndexNode@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3ADC0, 30 bytes. Default flags (no /EHsc).
// It is the deleting destructor VC7.1 generates for the shared libpk/PKCTRList.h template instance (the explicit instantiation emits the
// class's vtable and with it this function; the destructor is declared out of line (overlay FABLE_RETAIL_PKCTRLIST_DTOR), as retail calls it),
// as the landed PKCTRList<CListItem> row 0x00C09E00.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct SDriverIndexNode;         // the item type of this list instance (as the landed PKCTRList<SDriverIndexNode>::GetFirst 0x00C3AD70)

template class PKCTRList<SDriverIndexNode>;
