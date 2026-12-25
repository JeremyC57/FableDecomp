// Leaf: ??_GCKeyedTableItem@@UAEPAXI@Z
// Naming (kit C_PKTABLES_5, 2026-12-25): the self was ?ScalarDeletingDestructor_00c1ffe0@T@@QAEPAXI@Z.
// Name: ScalarDeletingDestructor_00c1ffe0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ScalarDeletingDestructor) says what the body does. descriptive_names.tsv basis generated:link-only:dtor-shape; later evidence replaces it.
//   Deleting destructor held only by the RTTI-less vftable at 0x012B3504 (slot 8); the table's landed class name CVtable_012b3504 is itself descriptive, so it is not name evidence; class not determinable.
//   The class token T is a stand-in; the landed CLandscapeBackgroundPatch was a label propagated across this body shape.
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_CNAMEDITEM_CTOR
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#define FABLE_RETAIL_CITEM_ITEM_DTORS          // the destructors are called out of line
#define FABLE_RETAIL_CITEM_EMIT_VFTABLE
#include "libpk/CItem.h"

namespace {   // Fidelity: scaffolding, not retail
CKeyedTableItem* EmitCKeyedTableItem()
{
    return new CKeyedTableItem(static_cast<CItemEmitVftable*>(0));
}
}
