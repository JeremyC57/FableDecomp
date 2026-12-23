// CEntryList::GetByIndex(unsigned long index) -- the entry of the row
// Leaf: ?GetByIndex@CEntryList@@UAEPAUCTableEntry@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34B70, 13 bytes, `ret 4`. Slot 7 of table 0x012B4FEC.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

CTableEntry* CEntryList::GetByIndex(unsigned long index)
{
    return reinterpret_cast<CTableEntry*>(m_entries.m_data[index]);
}
