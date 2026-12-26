// PKCTRList<CStreamBuffer>::`scalar deleting destructor'(unsigned int) -- runs ~PKCTRList<CStreamBuffer> 0x00C227C0, then frees the object when flag bit 0 is set
// Leaf: ??_G?$PKCTRList@UCStreamBuffer@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C23990, 30 bytes: slot 4 of the class table 0x012B3A38, whose other functions are landed as members of PKCTRList<CStreamBuffer>.
// Identity: descriptive, libpk has no PDB or RTTI; the class template is that of the landed list rows (libpk/PKCTRList.h, 0x00C2F590 has the same form).
// Naming (kit C_LISTDEL_1): the self was ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
// TU: VC7.1 writes it beside the class table, which the instance below emits; the destructor is out of line, as Fable.exe calls it.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct CStreamBuffer;

template class PKCTRList<CStreamBuffer>;
