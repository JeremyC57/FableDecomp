// PKCTRItemAdapter<CSoundResource>::~PKCTRItemAdapter() -- empty destructor: only the base vtable store is left
// Leaf: ??1?$PKCTRItemAdapter@UCSoundResource@@@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2B080, 7 bytes, thiscall, plain `ret`.
// Identity (descriptive; the template name is invented, libpk has no PDB or RTTI): called by the deleting destructor 0x00C2B0B0 in slot 1 of vtable 0x012B4250, the adapter that the landed PKCTRList<CSoundResource>::ForEach 0x00C2B030 builds.
// Shape: the own vtable store is dead before the inlined base destructor, so only the store of the base vtable 0x012B1C90 is left.
// Naming (GEN5, 2026-12-22, kit GEN_GDP_A): the self was ??1T@@QAE@XZ.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CSoundResource;           // the item type: that of the landed PKCTRList<CSoundResource>::ForEach 0x00C2B030, which stores the table 0x012B4250
template struct PKCTRItemAdapter<CSoundResource>;
