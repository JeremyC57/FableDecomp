// CTableRow::GetCount() -- the number of entries
// Leaf: ?GetCount@CTableRow@@QAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C42AC0, 4 bytes. Callers: 0x00C34A40, 0x00C34A50, 0x00C34DF0 and 0x00C34FF0.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

unsigned long CTableRow::GetCount()
{
    return m_entries.m_count;
}
