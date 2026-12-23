// CRowTable::GetAt(unsigned long row, unsigned long column) -- the entry of the row and column
// Leaf: ?GetAt@CRowTable@@UAEPAUCTableEntry@@KK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34E20, 23 bytes, `ret 8`. Slot 6 of table 0x012B501C.
// Shape: the row goes through a local, so that it is loaded before the column.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

CTableEntry* CRowTable::GetAt(unsigned long row, unsigned long column)
{
    CTableRow* entries = m_rows.m_data[row];
    return entries->GetAt(column);
}
