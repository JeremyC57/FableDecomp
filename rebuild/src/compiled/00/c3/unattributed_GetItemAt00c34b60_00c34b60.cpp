// CEntryList::GetAt(unsigned long row, unsigned long column) -- the entry of the row; the column is not read
// Leaf: ?GetAt@CEntryList@@UAEPAUCTableEntry@@KK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34B60, 13 bytes, `ret 8`. Slot 6 of table 0x012B4FEC.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

CTableEntry* CEntryList::GetAt(unsigned long row, unsigned long)
{
    return reinterpret_cast<CTableEntry*>(m_entries.m_data[row]);
}
