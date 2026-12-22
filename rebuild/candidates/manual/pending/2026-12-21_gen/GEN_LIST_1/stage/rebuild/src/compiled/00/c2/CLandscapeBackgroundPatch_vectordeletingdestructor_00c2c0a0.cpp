// PKCTRList<CSoundEmitter>::`scalar deleting destructor'(unsigned int) -- runs ~PKCTRList<CSoundEmitter> (0x00C2BF90) and frees the object when bit 0 of the flags is set
// Leaf: ??_G?$PKCTRList@VCSoundEmitter@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2C0A0, 30 bytes. Default flags (no /EHsc).
// Identity (descriptive; libpk has no PDB or RTTI): slot 4 of the abstract list vtable 0x012B44C8; the item type is that of the landed PKCTRList<CSoundEmitter>::ForEach 0x00C2C0D0 in slot 10 of the same table.
// Shape: the explicit instantiation emits the class's vtable and with it this function; the destructor is declared out of line (FABLE_RETAIL_PKCTRLIST_DTOR), as retail calls it.
//   Same form as the landed PKCTRList<CDriver> row 0x00C0F270.
// Naming (GEN5, 2026-12-22, kit GEN_LIST_1): the self was ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

class CSoundEmitter;           // the item type: the landed PKCTRList<CSoundEmitter>::ForEach 0x00C2C0D0 in slot 10 of the same table

template class PKCTRList<CSoundEmitter>;
