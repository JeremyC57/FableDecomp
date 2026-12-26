// PKCTRList<CSoundAtmosChannel>::`scalar deleting destructor'(unsigned int) -- runs the destructor 0x00C15150 and frees the object when bit 0 of the flags is set
// Leaf: ??_G?$PKCTRList@VCSoundAtmosChannel@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C15270, 30 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 4 of the table 0x012B2848. Class: libpk/PKCTRList.h.
// Naming (kit C_EVENT_LISTS_1, 2026-12-23): the self was ?ScalarDeletingDestructor_00c15270@T@@QAEPAXI@Z.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

class CSoundAtmosChannel;

template class PKCTRList<CSoundAtmosChannel>;
