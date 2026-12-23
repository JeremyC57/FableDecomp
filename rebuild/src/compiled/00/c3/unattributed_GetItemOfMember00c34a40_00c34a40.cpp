// CSingleRowTable::GetColumnCount(unsigned long row) -- the number of entries; the row is not read
// Leaf: ?GetColumnCount@CSingleRowTable@@UAEKK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34A40, 11 bytes, `ret 4`. Slot 4 of table 0x012B4FBC.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

unsigned long CSingleRowTable::GetColumnCount(unsigned long)
{
    return m_row.GetCount();
}
