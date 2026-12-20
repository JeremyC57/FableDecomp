// PKCTRList<CBufferedSample>::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of libpk's typed list front over CBufferedSample (vtable 0x012B2248 slot 4): runs ~PKCTRList<CBufferedSample> (0x00C0F030) and frees the object when bit 0 of the flags is set
// Leaf: ??_G?$PKCTRList@UCBufferedSample@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C0F160, 30 bytes. Default flags (no /EHsc).
// It is the deleting destructor VC7.1 generates for the shared libpk/PKCTRList.h template instance (the explicit instantiation emits the
// class's vtable and with it this function; the destructor is declared out of line (overlay FABLE_RETAIL_PKCTRLIST_DTOR), as retail calls it),
// as the landed PKCTRList<CListItem> row 0x00C09E00.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct CBufferedSample;          // the item type of this list instance (as the landed PKCTRList<CBufferedSample>::GetFirst 0x00C0F110)

template class PKCTRList<CBufferedSample>;
