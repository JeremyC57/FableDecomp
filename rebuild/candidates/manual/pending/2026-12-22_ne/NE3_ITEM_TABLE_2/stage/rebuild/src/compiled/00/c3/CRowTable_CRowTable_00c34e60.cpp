// CRowTable::~CRowTable() -- removes and deletes the rows from the last one on, then frees the array
// Leaf: ??1CRowTable@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34E60, 203 bytes. Called by the deleting destructor 0x00C350D0 (slot 11 of table 0x012B501C) and by the owners at 0x00C1F5F0, 0x00C20000 and 0x00C201D0.
// Shape: as ~CEntryList 0x00C34B80, with the delete of the row.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CPTRARRAY_REMOVE
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

CRowTable::~CRowTable()
{
    for (unsigned long count = m_rows.m_count; count != 0; count = m_rows.m_count) {
        CTableRow* row = m_rows.m_data[count - 1];
        m_rows.Remove(row);
        delete row;
    }
}
