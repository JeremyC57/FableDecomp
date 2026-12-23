// CSingleRowTable::Insert(unsigned long row, CTableEntry* entry) -- only row 0 exists (-2 otherwise); the entry is appended to it
// Leaf: ?Insert@CSingleRowTable@@UAEJKPAUCTableEntry@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34A10, 34 bytes, `ret 8`. Slot 3 of table 0x012B4FBC.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

long CSingleRowTable::Insert(unsigned long row, CTableEntry* entry)
{
    if (row > 0)
        return -2;
    m_row.Add(entry);
    return 0;
}
