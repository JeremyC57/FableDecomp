// PKCTRList<CAmbientEmitter>::`scalar deleting destructor'(unsigned int) -- runs ~PKCTRList<CAmbientEmitter> (0x00C36790) and frees the object when bit 0 of the flags is set
// Leaf: ??_G?$PKCTRList@VCAmbientEmitter@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C36890, 30 bytes. Default flags (no /EHsc).
// Identity (descriptive; libpk has no PDB or RTTI): slot 4 of the abstract list vtable 0x012B50F0; the item type is that of the landed PKCTRList<CAmbientEmitter>::ForEach 0x00C368C0 in slot 10 of the same table.
// Shape: the explicit instantiation emits the class's vtable and with it this function; the destructor is declared out of line (FABLE_RETAIL_PKCTRLIST_DTOR), as retail calls it.
//   Same form as the landed PKCTRList<CDriver> row 0x00C0F270.
// Naming (GEN5, 2026-12-22, kit GEN_LIST_1): the self was ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

class CAmbientEmitter;           // the item type: the landed PKCTRList<CAmbientEmitter>::ForEach 0x00C368C0 in slot 10 of the same table

template class PKCTRList<CAmbientEmitter>;
