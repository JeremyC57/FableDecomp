// CSingleRowTable::Remove(unsigned long row, unsigned long column) -- removes the entry of the column; the row is not read
// Leaf: ?Remove@CSingleRowTable@@UAEXKK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34A90, 16 bytes, `ret 8`. Slot 8 of table 0x012B4FBC.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

void CSingleRowTable::Remove(unsigned long, unsigned long column)
{
    m_row.RemoveAt(column);
}
