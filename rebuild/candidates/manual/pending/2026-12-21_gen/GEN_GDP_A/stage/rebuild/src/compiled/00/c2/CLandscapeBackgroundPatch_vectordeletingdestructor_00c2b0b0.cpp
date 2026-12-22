// PKCTRItemAdapter<CSoundResource>::`scalar deleting destructor'(unsigned int) -- calls the destructor 0x00C2B080, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_G?$PKCTRItemAdapter@UCSoundResource@@@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2B0B0, 30 bytes, thiscall `ret 4`.
// Identity (descriptive; the template name is invented, libpk has no PDB or RTTI): slot 1 of vtable 0x012B4250, the adapter that the landed PKCTRList<CSoundResource>::ForEach 0x00C2B030 builds; the item type is that of the ForEach.
// Shape: the explicit instantiation emits the vtable and with it this function; /EHsc -- without it VC7.1 expands the destructor here (31 bytes).
// Naming (GEN5, 2026-12-22, kit GEN_GDP_A): the self was ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CSoundResource;           // the item type: that of the landed PKCTRList<CSoundResource>::ForEach 0x00C2B030, which stores the table 0x012B4250
template struct PKCTRItemAdapter<CSoundResource>;
