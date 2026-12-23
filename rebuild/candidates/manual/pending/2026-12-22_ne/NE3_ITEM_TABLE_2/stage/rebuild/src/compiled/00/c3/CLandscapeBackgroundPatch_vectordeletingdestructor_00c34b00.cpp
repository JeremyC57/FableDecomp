// CSingleRowTable::`scalar deleting destructor'(unsigned int flags) -- the destructor, then free the table when bit 0 is set
// Leaf: ??_GCSingleRowTable@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34B00, 30 bytes, `ret 4`. Slot 11 of table 0x012B4FBC; calls 0x00C349C0.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#define FABLE_RETAIL_CITEM_EMIT_VFTABLE
#include "libpk/CItem.h"

namespace {
// Fidelity: scaffolding, not retail: constructs an object through the header's scaffolding constructor, so that the unit emits the class table and with it the
// deleting destructor. Never called.
CSingleRowTable* EmitCSingleRowTable()
{
    return new CSingleRowTable(static_cast<CItemEmitVftable*>(0));
}
}
