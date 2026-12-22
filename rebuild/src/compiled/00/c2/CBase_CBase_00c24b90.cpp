// PKCTRItemAdapter<CStreamBuffer>::~PKCTRItemAdapter() -- empty destructor: only the base vtable store is left
// Leaf: ??1?$PKCTRItemAdapter@UCStreamBuffer@@@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C24B90, 7 bytes, thiscall, plain `ret`.
// Identity (descriptive; the template name is invented, libpk has no PDB or RTTI): called by the deleting destructor 0x00C24BC0 in slot 1 of vtable 0x012B3BF0, the adapter that the landed PKCTRList<CStreamBuffer>::ForEach 0x00C24B40 builds.
// Shape: the own vtable store is dead before the inlined base destructor, so only the store of the base vtable 0x012B1C90 is left.
// Naming (GEN5, 2026-12-22, kit GEN_GDP_B): the self was ??1T@@QAE@XZ.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CStreamBuffer;           // the item type: that of the landed PKCTRList<CStreamBuffer>::ForEach 0x00C24B40, which stores the table 0x012B3BF0
template struct PKCTRItemAdapter<CStreamBuffer>;
