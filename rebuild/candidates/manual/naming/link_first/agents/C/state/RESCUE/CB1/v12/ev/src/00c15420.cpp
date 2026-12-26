// PKCTRItemAdapter<CSoundAtmosChannel>::`scalar deleting destructor'(unsigned int) -- calls the destructor 0x00C153F0, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_G?$PKCTRItemAdapter@VCSoundAtmosChannel@@@@UAEPAXI@Z
// Naming (kit C_EVENT_LISTS_1, 2026-12-26): the item class was CEvent; the list holds the channels of an atmosphere or of the system, objects of the table 0x012B53B0 (libpk/CSoundAtmos.h).
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C15420, 30 bytes, thiscall `ret 4`.
// Identity (descriptive; the template name is invented, libpk has no PDB or RTTI): slot 1 of vtable 0x012B28C8, the adapter that the landed PKCTRList<CSoundAtmosChannel>::ForEach 0x00C153A0 builds; the item type is that of the ForEach.
// Shape: the explicit instantiation emits the vtable and with it this function; /EHsc -- without it VC7.1 expands the destructor here (31 bytes).
// Naming (GEN5, 2026-12-22, kit GEN_GDP_B): the self was ?ScalarDeletingDestructor_00c15420@T@@QAEPAXI@Z.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

class CSoundAtmosChannel;           // the item type: that of the landed PKCTRList<CSoundAtmosChannel>::ForEach 0x00C153A0, which stores the table 0x012B28C8
template struct PKCTRItemAdapter<CSoundAtmosChannel>;
