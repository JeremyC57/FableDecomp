// PKCTRList<CDeferredTrigger>::`scalar deleting destructor'(unsigned int) -- runs the destructor 0x00C0EF90 and frees the object when bit 0 of the flags is set
// Leaf: ??_G?$PKCTRList@UCDeferredTrigger@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F380, 30 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 4 of the table 0x012B22C8. Class: libpk/PKCTRList.h; the item is what the bank's member 0x00C0E9E0 adds to the list.
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the self was ?VecDel@T@@QAEPAXI@Z.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct CDeferredTrigger;

template class PKCTRList<CDeferredTrigger>;
