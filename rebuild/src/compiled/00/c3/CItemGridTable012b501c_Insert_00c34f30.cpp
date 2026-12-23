// CRowTable::Insert(unsigned long row, CTableEntry* entry) -- appends to an existing row, or appends a new row that holds the entry; 0
// Leaf: ?Insert@CRowTable@@UAEJKPAUCTableEntry@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34F30, 180 bytes, `ret 8`. Slot 3 of table 0x012B501C.
// Shape: the row count goes through a local; CPtrArray::Add is expanded for the new row.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

long CRowTable::Insert(unsigned long row, CTableEntry* entry)
{
    unsigned long count = m_rows.m_count;
    if (row < count) {
        m_rows.m_data[row]->Add(entry);
        return 0;
    }
    CTableRow* added = new CTableRow;
    added->Add(entry);
    m_rows.Add(added);
    return 0;
}
