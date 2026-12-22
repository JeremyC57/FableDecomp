// PKCTRItemAdapter<SSampleIndexNode>::`scalar deleting destructor'(unsigned int) -- calls the destructor 0x00C3B3D0, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_G?$PKCTRItemAdapter@USSampleIndexNode@@@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3B400, 30 bytes, thiscall `ret 4`.
// Identity (descriptive; the template name is invented, libpk has no PDB or RTTI): slot 1 of vtable 0x012B5600, the adapter that the landed PKCTRList<SSampleIndexNode>::ForEach 0x00C3B380 builds; the item type is that of the ForEach.
// Shape: the explicit instantiation emits the vtable and with it this function; /EHsc -- without it VC7.1 expands the destructor here (31 bytes).
// Naming (GEN5, 2026-12-22, kit GEN_GDP_A): the self was ?ScalarDeletingDestructor_00c3b400@T@@QAEPAXI@Z.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct SSampleIndexNode;           // the item type: that of the landed PKCTRList<SSampleIndexNode>::ForEach 0x00C3B380, which stores the table 0x012B5600
template struct PKCTRItemAdapter<SSampleIndexNode>;
