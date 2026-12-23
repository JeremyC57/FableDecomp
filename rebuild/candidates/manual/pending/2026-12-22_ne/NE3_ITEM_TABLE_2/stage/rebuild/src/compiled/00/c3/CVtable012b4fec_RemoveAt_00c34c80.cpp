// CEntryList::Remove(unsigned long row, unsigned long column) -- removes the entry of the row, by value; the column is not read
// Leaf: ?Remove@CEntryList@@UAEXKK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34C80, 22 bytes, `ret 8`. Slot 8 of table 0x012B4FEC.
// Callee: CPtrArray<CBlendEntry*>::Remove 0x00C1E900.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

void CEntryList::Remove(unsigned long row, unsigned long)
{
    m_entries.Remove(m_entries.m_data[row]);
}
