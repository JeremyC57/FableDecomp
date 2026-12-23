// CRowTable::GetRowCount() -- the number of rows
// Leaf: ?GetRowCount@CRowTable@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34E10, 4 bytes. Slot 5 of table 0x012B501C.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

unsigned long CRowTable::GetRowCount()
{
    return m_rows.m_count;
}
