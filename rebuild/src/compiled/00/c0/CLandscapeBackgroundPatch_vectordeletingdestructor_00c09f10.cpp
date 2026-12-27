// PKCTRList<CStreamSoundBank>::`scalar deleting destructor'(unsigned int) -- runs the destructor 0x00C098D0 and frees the object when bit 0 of the flags is set
// Leaf: ??_G?$PKCTRList@VCStreamSoundBank@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C09F10, 30 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 4 of the table 0x012B1C00. Class: libpk/PKCTRList.h.
// Naming (kit C_BANK_CLASS_1, 2026-12-26): the self was ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

class CStreamSoundBank;

template class PKCTRList<CStreamSoundBank>;
