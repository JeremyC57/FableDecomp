// CEntryList::~CEntryList() -- removes the entries from the last one on, then frees the array
// Leaf: ??1CEntryList@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34B80, 177 bytes. Called by the deleting destructor 0x00C34CB0 (slot 11 of table 0x012B4FEC) and by the owners at 0x00C1F5A0, 0x00C1FF90 and 0x00C20150.
// Shape: the count is read again for each pass and is the loop variable; Remove is expanded.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CPTRARRAY_REMOVE
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

CEntryList::~CEntryList()
{
    for (unsigned long count = m_entries.m_count; count != 0; count = m_entries.m_count)
        m_entries.Remove(m_entries.m_data[count - 1]);
}
