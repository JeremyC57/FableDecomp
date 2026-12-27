// PKCTRItemAdapter<CCodaPlayback>::~PKCTRItemAdapter() -- empty destructor: only the base vtable store is left
// Leaf: ??1?$PKCTRItemAdapter@UCCodaPlayback@@@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C24990, 7 bytes, thiscall, plain `ret`.
// Identity (descriptive; the template name is invented, libpk has no PDB or RTTI): called by the deleting destructor 0x00C249C0 in slot 1 of vtable 0x012B3BA0, the adapter that the landed PKCTRList<CCodaPlayback>::ForEach 0x00C24940 builds.
// Shape: the own vtable store is dead before the inlined base destructor, so only the store of the base vtable 0x012B1C90 is left.
// Naming (GEN5, 2026-12-22, kit GEN_GDP_B): the self was ??1T@@QAE@XZ.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self had the item type CSoundEventEntry, a stand-in for CCodaPlayback, the type that the ForEach 0x00C24940 takes with this kit.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CCodaPlayback;           // the item type: that of the landed PKCTRList<CCodaPlayback>::ForEach 0x00C24940, which stores the table 0x012B3BA0
template struct PKCTRItemAdapter<CCodaPlayback>;
