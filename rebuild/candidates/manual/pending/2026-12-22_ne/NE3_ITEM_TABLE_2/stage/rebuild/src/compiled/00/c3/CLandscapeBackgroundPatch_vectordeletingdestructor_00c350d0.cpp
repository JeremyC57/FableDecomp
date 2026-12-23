// CRowTable::`scalar deleting destructor'(unsigned int flags) -- the destructor, then free the table when bit 0 is set
// Leaf: ??_GCRowTable@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C350D0, 30 bytes, `ret 4`. Slot 11 of table 0x012B501C; calls 0x00C34E60.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#define FABLE_RETAIL_CITEM_EMIT_VFTABLE
#include "libpk/CItem.h"

namespace {
// Fidelity: scaffolding, not retail: constructs an object through the header's scaffolding constructor, so that the unit emits the class table and with it the
// deleting destructor. Never called.
CRowTable* EmitCRowTable()
{
    return new CRowTable(static_cast<CItemEmitVftable*>(0));
}
}
