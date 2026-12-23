// CRowTable::GetByIndex(unsigned long index) -- the next random entry of the row
// Leaf: ?GetByIndex@CRowTable@@UAEPAUCTableEntry@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34E40, 18 bytes, `ret 4`. Slot 7 of table 0x012B501C.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

CTableEntry* CRowTable::GetByIndex(unsigned long index)
{
    return m_rows.m_data[index]->PickNext();
}
