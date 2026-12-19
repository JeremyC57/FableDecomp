// PKCTRList<SRegionNode>::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of libpk's typed list front over SRegionNode (vtable 0x012B7D68 slot 4): runs ~PKCTRList<SRegionNode> (0x00C469C0) and frees the object when bit 0 of the flags is set
// Leaf: ??_G?$PKCTRList@USRegionNode@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C46AC0, 30 bytes. Default flags (no /EHsc).
// It is the deleting destructor VC7.1 generates for the shared libpk/PKCTRList.h template instance (the explicit instantiation emits the
// class's vtable and with it this function; the destructor is declared out of line (overlay FABLE_RETAIL_PKCTRLIST_DTOR), as retail calls it),
// as the landed PKCTRList<CListItem> row 0x00C09E00.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct SRegionNode;              // the item type of this list instance (as the landed PKCTRList<SRegionNode>::GetFirst 0x00C46A70)

template class PKCTRList<SRegionNode>;
