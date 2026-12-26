// PKCTRList<SRegionNode>'s deleting destructor
// Leaf: ??_G?$PKCTRList@USRegionNode@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C46AC0, 30 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 4 of the abstract table 0x012B7D68. The explicit instantiation emits the table and with it this function; the destructor is declared out of line, as retail calls it.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct SRegionNode;

template class PKCTRList<SRegionNode>;
