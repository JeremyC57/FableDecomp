// CSingleItemTable::`scalar deleting destructor'(unsigned int flags) -- the destructor, then free the object when bit 0 is set
// Leaf: ??_GCSingleItemTable@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35190, 30 bytes. Slot 11 of table 0x012B504C.
// Shape: both are written by the compiler; under /EHsc it calls 0x00C1F540, without it the destructor is expanded.
// Flags: /EHsc
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_EMIT_VFTABLE
#include "libpk/CItem.h"

namespace {
// Fidelity: scaffolding, not retail: constructs an object through the header's scaffolding constructor, so that the unit emits the class table and with it the
// deleting destructor. Never called.
CSingleItemTable* EmitCSingleItemTable()
{
    return new CSingleItemTable(static_cast<CItemEmitVftable*>(0));
}
}
