// PKCTRList<CResourceWorld>::`scalar deleting destructor'(unsigned int) -- runs ~PKCTRList<CResourceWorld> 0x00C2ACB0, then frees the object when flag bit 0 is set
// Leaf: ??_G?$PKCTRList@UCResourceWorld@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2AF00, 30 bytes: slot 4 of the class table 0x012B41D0, whose other functions are landed as members of PKCTRList<CResourceWorld>.
// Identity: descriptive, libpk has no PDB or RTTI; the class template is that of the landed list rows (libpk/PKCTRList.h, 0x00C2F590 has the same form).
// Naming (kit C_LISTDEL_1): the self was ?ScalarDeletingDestructor_00c2af00@T@@QAEPAXI@Z.
// TU: VC7.1 writes it beside the class table, which the instance below emits; the destructor is out of line, as Fable.exe calls it.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct CResourceWorld;

template class PKCTRList<CResourceWorld>;
