// PKCTRItemAdapter<CStreamSoundBank>::~PKCTRItemAdapter() -- empty destructor: only the base vtable store is left
// Leaf: ??1?$PKCTRItemAdapter@VCStreamSoundBank@@@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0A400, 7 bytes, thiscall, plain `ret`.
// Identity (descriptive; the template name is invented, libpk has no PDB or RTTI): called by the deleting destructor 0x00C0A430 in slot 1 of vtable 0x012B1D44, the adapter that the landed PKCTRList<CStreamSoundBank>::ForEach 0x00C0A3B0 builds.
// Shape: the own vtable store is dead before the inlined base destructor, so only the store of the base vtable 0x012B1C90 is left.
// Naming (GEN5, 2026-12-22, kit GEN_GDP_A): the self was ??1T@@QAE@XZ.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

class CStreamSoundBank;           // the item type: that of the landed PKCTRList<CStreamSoundBank>::ForEach 0x00C0A3B0, which stores the table 0x012B1D44
template struct PKCTRItemAdapter<CStreamSoundBank>;
