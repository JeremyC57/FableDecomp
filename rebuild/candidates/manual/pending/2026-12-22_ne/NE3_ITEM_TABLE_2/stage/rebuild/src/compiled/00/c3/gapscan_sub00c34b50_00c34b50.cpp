// CEntryList::GetRowCount() -- the number of entries
// Leaf: ?GetRowCount@CEntryList@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34B50, 4 bytes. Slot 5 of table 0x012B4FEC.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

unsigned long CEntryList::GetRowCount()
{
    return m_entries.m_count;
}
