// CTableRow::`scalar deleting destructor'(unsigned int flags) -- the destructor, then free the row when bit 0 is set
// Leaf: ??_GCTableRow@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34CD0, 30 bytes, `ret 4`. No reference in retail: the compiler writes it beside each `delete` of a row (0x00C34E60 and 0x00C34FF0 expand it).
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

namespace {
// Fidelity: scaffolding, not retail: deletes a row, so that the unit emits the helper. Never called.
void DeleteRow(CTableRow* row)
{
    delete row;
}
}
