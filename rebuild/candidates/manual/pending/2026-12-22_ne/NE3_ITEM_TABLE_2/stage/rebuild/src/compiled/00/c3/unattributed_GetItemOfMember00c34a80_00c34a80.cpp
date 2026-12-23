// CSingleRowTable::GetByIndex(unsigned long index) -- the next random entry; the index is not read
// Leaf: ?GetByIndex@CSingleRowTable@@UAEPAUCTableEntry@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34A80, 11 bytes, `ret 4`. Slot 7 of table 0x012B4FBC.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

CTableEntry* CSingleRowTable::GetByIndex(unsigned long)
{
    return m_row.PickNext();
}
