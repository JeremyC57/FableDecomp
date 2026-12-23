// CRowTable::Remove(unsigned long row, unsigned long column) -- removes the entry; a row left empty is removed and deleted
// Leaf: ?Remove@CRowTable@@UAEXKK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34FF0, 71 bytes, `ret 8`. Slot 8 of table 0x012B501C.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

void CRowTable::Remove(unsigned long row, unsigned long column)
{
    CTableRow* entries = m_rows.m_data[row];
    entries->RemoveAt(column);
    if (entries->GetCount() == 0) {
        m_rows.Remove(entries);
        delete entries;
    }
}
