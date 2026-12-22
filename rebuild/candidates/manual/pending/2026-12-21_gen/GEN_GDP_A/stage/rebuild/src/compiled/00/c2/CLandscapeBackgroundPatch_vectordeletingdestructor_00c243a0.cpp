// PKCTRItemAdapter<CPooledResource>::`scalar deleting destructor'(unsigned int) -- calls the destructor 0x00C24370, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_G?$PKCTRItemAdapter@VCPooledResource@@@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C243A0, 30 bytes, thiscall `ret 4`.
// Identity (descriptive; the template name is invented, libpk has no PDB or RTTI): slot 1 of vtable 0x012B3AAC, the adapter that the landed PKCTRList<CPooledResource>::ForEach 0x00C24320 builds; the item type is that of the ForEach.
// Shape: the explicit instantiation emits the vtable and with it this function; /EHsc -- without it VC7.1 expands the destructor here (31 bytes).
// Naming (GEN5, 2026-12-22, kit GEN_GDP_A): the self was ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

class CPooledResource;           // the item type: that of the landed PKCTRList<CPooledResource>::ForEach 0x00C24320, which stores the table 0x012B3AAC
template struct PKCTRItemAdapter<CPooledResource>;
