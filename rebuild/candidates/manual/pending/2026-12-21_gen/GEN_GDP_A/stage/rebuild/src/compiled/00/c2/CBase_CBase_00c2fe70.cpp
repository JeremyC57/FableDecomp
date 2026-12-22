// PKCTRItemAdapter<CEventRecord>::~PKCTRItemAdapter() -- empty destructor: only the base vtable store is left
// Leaf: ??1?$PKCTRItemAdapter@UCEventRecord@@@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2FE70, 7 bytes, thiscall, plain `ret`.
// Identity (descriptive; the template name is invented, libpk has no PDB or RTTI): called by the deleting destructor 0x00C2FEA0 in slot 1 of vtable 0x012B4A68, the adapter that the landed PKCTRList<CEventRecord>::ForEach 0x00C2FE20 builds.
// Shape: the own vtable store is dead before the inlined base destructor, so only the store of the base vtable 0x012B1C90 is left.
// Naming (GEN5, 2026-12-22, kit GEN_GDP_A): the self was ??1T@@QAE@XZ.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CEventRecord;           // the item type: that of the landed PKCTRList<CEventRecord>::ForEach 0x00C2FE20, which stores the table 0x012B4A68
template struct PKCTRItemAdapter<CEventRecord>;
