// PKCTRList<CEventRecord>::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of libpk's typed list front over CEventRecord (vtable 0x012B4A18 slot 4): runs ~PKCTRList<CEventRecord> (0x00C2F3A0) and frees the object when bit 0 of the flags is set
// Leaf: ??_G?$PKCTRList@UCEventRecord@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2F7B0, 30 bytes. Default flags (no /EHsc).
// It is the deleting destructor VC7.1 generates for the shared libpk/PKCTRList.h template instance (the explicit instantiation emits the
// class's vtable and with it this function; the destructor is declared out of line (overlay FABLE_RETAIL_PKCTRLIST_DTOR), as retail calls it),
// as the landed PKCTRList<CListItem> row 0x00C09E00.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct CEventRecord;             // the item type of this list instance (as the landed PKCTRList<CEventRecord>::GetFirst 0x00C2F760)

template class PKCTRList<CEventRecord>;
