// CEntryList::`scalar deleting destructor'(unsigned int flags) -- the destructor, then free the table when bit 0 is set
// Leaf: ??_GCEntryList@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34CB0, 30 bytes, `ret 4`. Slot 11 of table 0x012B4FEC; calls 0x00C34B80.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#define FABLE_RETAIL_CITEM_EMIT_VFTABLE
#include "libpk/CItem.h"

namespace {
// Fidelity: scaffolding, not retail: constructs an object through the header's scaffolding constructor, so that the unit emits the class table and with it the
// deleting destructor. Never called.
CEntryList* EmitCEntryList()
{
    return new CEntryList(static_cast<CItemEmitVftable*>(0));
}
}
