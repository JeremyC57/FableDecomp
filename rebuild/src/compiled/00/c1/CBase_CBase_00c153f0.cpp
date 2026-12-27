// PKCTRItemAdapter<CSoundAtmosChannel>::~PKCTRItemAdapter() -- empty destructor: only the base vtable store is left
// Leaf: ??1?$PKCTRItemAdapter@VCSoundAtmosChannel@@@@UAE@XZ
// Naming (kit C_EVENT_LISTS_1, 2026-12-26): the item class was CEvent; the list holds the channels of an atmosphere or of the system, objects of the table 0x012B53B0 (libpk/CSoundAtmos.h).
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C153F0, 7 bytes, thiscall, plain `ret`.
// Identity (descriptive; the template name is invented, libpk has no PDB or RTTI): called by the deleting destructor 0x00C15420 in slot 1 of vtable 0x012B28C8, the adapter that the landed PKCTRList<CSoundAtmosChannel>::ForEach 0x00C153A0 builds.
// Shape: the own vtable store is dead before the inlined base destructor, so only the store of the base vtable 0x012B1C90 is left.
// Naming (GEN5, 2026-12-22, kit GEN_GDP_B): the self was ??1T@@QAE@XZ.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

class CSoundAtmosChannel;           // the item type: that of the landed PKCTRList<CSoundAtmosChannel>::ForEach 0x00C153A0, which stores the table 0x012B28C8
template struct PKCTRItemAdapter<CSoundAtmosChannel>;
