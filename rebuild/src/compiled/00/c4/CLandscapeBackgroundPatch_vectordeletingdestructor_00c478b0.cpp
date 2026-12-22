// PKCTRItemAdapter<CAmbientTrigger>::`scalar deleting destructor'(unsigned int) -- calls the destructor 0x00C47880, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_G?$PKCTRItemAdapter@VCAmbientTrigger@@@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C478B0, 30 bytes, thiscall `ret 4`.
// Identity (descriptive; the template name is invented, libpk has no PDB or RTTI): slot 1 of vtable 0x012B7EE8, the adapter that the landed PKCTRList<CAmbientTrigger>::ForEach 0x00C47830 builds; the item type is that of the ForEach.
// Shape: the explicit instantiation emits the vtable and with it this function; /EHsc -- without it VC7.1 expands the destructor here (31 bytes).
// Naming (GEN5, 2026-12-22, kit GEN_GDP_B): the self was ?ScalarDeletingDestructor_00c478b0@T@@QAEPAXI@Z.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

class CAmbientTrigger;           // the item type: that of the landed PKCTRList<CAmbientTrigger>::ForEach 0x00C47830, which stores the table 0x012B7EE8
template struct PKCTRItemAdapter<CAmbientTrigger>;
