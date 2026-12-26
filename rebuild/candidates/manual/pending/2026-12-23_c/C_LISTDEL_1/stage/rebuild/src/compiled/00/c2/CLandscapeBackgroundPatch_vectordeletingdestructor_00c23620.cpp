// PKCTRList<CPooledResource>::`scalar deleting destructor'(unsigned int) -- runs ~PKCTRList<CPooledResource> 0x00C22E80, then frees the object when flag bit 0 is set
// Leaf: ??_G?$PKCTRList@VCPooledResource@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C23620, 30 bytes: slot 4 of the class table 0x012B3938, whose other functions are landed as members of PKCTRList<CPooledResource>.
// Identity: descriptive, libpk has no PDB or RTTI; the class template is that of the landed list rows (libpk/PKCTRList.h, 0x00C2F590 has the same form).
// Naming (kit C_LISTDEL_1): the self was ?ScalarDeletingDestructor_00c23620@T@@QAEPAXI@Z.
// TU: VC7.1 writes it beside the class table, which the instance below emits; the destructor is out of line, as Fable.exe calls it.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

class CPooledResource;

template class PKCTRList<CPooledResource>;
