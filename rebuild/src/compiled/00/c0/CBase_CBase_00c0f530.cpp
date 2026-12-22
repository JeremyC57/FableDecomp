// PKCTRItemAdapter<CBufferedSample>::~PKCTRItemAdapter() -- empty destructor: only the base vtable store is left
// Leaf: ??1?$PKCTRItemAdapter@UCBufferedSample@@@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F530, 7 bytes, thiscall, plain `ret`.
// Identity (descriptive; the template name is invented, libpk has no PDB or RTTI): called by the deleting destructor 0x00C0F560 in slot 1 of vtable 0x012B2348, the adapter that the landed PKCTRList<CBufferedSample>::ForEach 0x00C0F4E0 builds.
// Shape: the own vtable store is dead before the inlined base destructor, so only the store of the base vtable 0x012B1C90 is left.
// Naming (GEN5, 2026-12-22, kit GEN_GDP_A): the self was ??1T@@QAE@XZ.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CBufferedSample;           // the item type: that of the landed PKCTRList<CBufferedSample>::ForEach 0x00C0F4E0, which stores the table 0x012B2348
template struct PKCTRItemAdapter<CBufferedSample>;
