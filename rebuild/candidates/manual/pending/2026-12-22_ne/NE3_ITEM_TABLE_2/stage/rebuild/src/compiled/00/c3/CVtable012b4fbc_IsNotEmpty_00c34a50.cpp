// CSingleRowTable::GetRowCount() -- 1 with any entry, else 0
// Leaf: ?GetRowCount@CSingleRowTable@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34A50, 17 bytes. Slot 5 of table 0x012B4FBC.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

unsigned long CSingleRowTable::GetRowCount()
{
    return m_row.GetCount() > 0;
}
