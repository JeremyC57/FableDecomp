// CSingleItemTable::GetByIndex(unsigned long index) -- the entry; the index is not read
// Leaf: ?GetByIndex@CSingleItemTable@@UAEPAUCTableEntry@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35150, 6 bytes, `ret 4`. Slot 7 of table 0x012B504C.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

CTableEntry* CSingleItemTable::GetByIndex(unsigned long)
{
    return m_pEntry;
}
