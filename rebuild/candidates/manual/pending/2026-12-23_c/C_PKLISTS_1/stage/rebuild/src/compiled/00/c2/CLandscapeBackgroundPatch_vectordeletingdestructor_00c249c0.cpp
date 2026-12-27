// PKCTRItemAdapter<CCodaPlayback>::`scalar deleting destructor'(unsigned int) -- calls the destructor 0x00C24990, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_G?$PKCTRItemAdapter@UCCodaPlayback@@@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C249C0, 30 bytes, thiscall `ret 4`.
// Identity (descriptive; the template name is invented, libpk has no PDB or RTTI): slot 1 of vtable 0x012B3BA0, the adapter that the landed PKCTRList<CCodaPlayback>::ForEach 0x00C24940 builds; the item type is that of the ForEach.
// Shape: the explicit instantiation emits the vtable and with it this function; /EHsc -- without it VC7.1 expands the destructor here (31 bytes).
// Naming (GEN5, 2026-12-22, kit GEN_GDP_B): the self was ?ScalarDeletingDestructor_00c249c0@T@@QAEPAXI@Z.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self had the item type CSoundEventEntry, a stand-in for CCodaPlayback, the type that the ForEach 0x00C24940 takes with this kit.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CCodaPlayback;           // the item type: that of the landed PKCTRList<CCodaPlayback>::ForEach 0x00C24940, which stores the table 0x012B3BA0
template struct PKCTRItemAdapter<CCodaPlayback>;
