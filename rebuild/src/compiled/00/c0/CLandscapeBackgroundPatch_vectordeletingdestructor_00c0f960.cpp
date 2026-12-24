// PKCTRItemAdapter<CDeferredTrigger>::`scalar deleting destructor'(unsigned int) -- calls the destructor 0x00C0F930, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_G?$PKCTRItemAdapter@UCDeferredTrigger@@@@UAEPAXI@Z
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the item class was CQueuedEvent; the record holds key, offset and size, and slot 4 of the bank (LHA::CBank::GetDeferredTriggerParams) looks it up.
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F960, 30 bytes, thiscall `ret 4`.
// Identity (descriptive; the template name is invented, libpk has no PDB or RTTI): slot 1 of vtable 0x012B23E8, the adapter that the landed PKCTRList<CDeferredTrigger>::ForEach 0x00C0F8E0 builds; the item type is that of the ForEach.
// Shape: the explicit instantiation emits the vtable and with it this function; /EHsc -- without it VC7.1 expands the destructor here (31 bytes).
// Naming (GEN5, 2026-12-22, kit GEN_GDP_A): the self was ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CDeferredTrigger;           // the item type: that of the landed PKCTRList<CDeferredTrigger>::ForEach 0x00C0F8E0, which stores the table 0x012B23E8
template struct PKCTRItemAdapter<CDeferredTrigger>;
