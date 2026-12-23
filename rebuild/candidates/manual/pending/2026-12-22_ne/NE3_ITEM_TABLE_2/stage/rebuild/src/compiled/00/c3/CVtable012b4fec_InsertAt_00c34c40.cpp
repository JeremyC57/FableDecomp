// CEntryList::Insert(unsigned long row, CTableEntry* entry) -- an existing row refuses (-1), else the entry is appended (0)
// Leaf: ?Insert@CEntryList@@UAEJKPAUCTableEntry@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34C40, 59 bytes, `ret 8`. Slot 3 of table 0x012B4FEC.
// Callee: CPtrArray<CBlendEntry*>::Grow 0x00C1E640.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

long CEntryList::Insert(unsigned long row, CTableEntry* entry)
{
    if (row < m_entries.m_count)
        return -1;
    m_entries.Add(reinterpret_cast<CBlendEntry*>(entry));
    return 0;
}
