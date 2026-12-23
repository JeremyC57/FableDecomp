// CRowTable::GetColumnCount(unsigned long row) -- the number of entries of the row
// Leaf: ?GetColumnCount@CRowTable@@UAEKK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34DF0, 18 bytes, `ret 4`. Slot 4 of table 0x012B501C.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

unsigned long CRowTable::GetColumnCount(unsigned long row)
{
    return m_rows.m_data[row]->GetCount();
}
