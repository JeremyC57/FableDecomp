// PKCTRItemAdapter<CDeferredTrigger>::~PKCTRItemAdapter() -- empty destructor: only the base vtable store is left
// Leaf: ??1?$PKCTRItemAdapter@UCDeferredTrigger@@@@UAE@XZ
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the item class was CQueuedEvent; the record holds key, offset and size, and slot 4 of the bank (LHA::CBank::GetDeferredTriggerParams) looks it up.
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F930, 7 bytes, thiscall, plain `ret`.
// Identity (descriptive; the template name is invented, libpk has no PDB or RTTI): called by the deleting destructor 0x00C0F960 in slot 1 of vtable 0x012B23E8, the adapter that the landed PKCTRList<CDeferredTrigger>::ForEach 0x00C0F8E0 builds.
// Shape: the own vtable store is dead before the inlined base destructor, so only the store of the base vtable 0x012B1C90 is left.
// Naming (GEN5, 2026-12-22, kit GEN_GDP_A): the self was ??1T@@QAE@XZ.
#define FABLE_RETAIL_ITEM_ADAPTERS
#include "libpk/PKCTRList.h"   // the adapter template (descriptive libpk model)

struct CDeferredTrigger;           // the item type: that of the landed PKCTRList<CDeferredTrigger>::ForEach 0x00C0F8E0, which stores the table 0x012B23E8
template struct PKCTRItemAdapter<CDeferredTrigger>;
