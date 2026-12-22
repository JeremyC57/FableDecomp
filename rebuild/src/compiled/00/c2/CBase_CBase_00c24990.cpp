// PKCTRItemAdapter<CSoundEventEntry>::~PKCTRItemAdapter() -- empty destructor: only the base vtable store is left
// Leaf: ??1?$PKCTRItemAdapter@UCSoundEventEntry@@@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C24990, 7 bytes, thiscall, plain `ret`.
// Identity (descriptive; the template name is invented, libpk has no PDB or RTTI): called by the deleting destructor 0x00C249C0 in slot 1 of vtable 0x012B3BA0, the adapter that the landed PKCTRList<CSoundEventEntry>::ForEach 0x00C24940 builds.
// Shape: the own vtable store is dead before the inlined base destructor, so only the store of the base vtable 0x012B1C90 is left.
// Naming (GEN5, 2026-12-22, kit GEN_GDP_B): the self was ??1T@@QAE@XZ.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CSoundEventEntry;           // the item type: that of the landed PKCTRList<CSoundEventEntry>::ForEach 0x00C24940, which stores the table 0x012B3BA0
template struct PKCTRItemAdapter<CSoundEventEntry>;
