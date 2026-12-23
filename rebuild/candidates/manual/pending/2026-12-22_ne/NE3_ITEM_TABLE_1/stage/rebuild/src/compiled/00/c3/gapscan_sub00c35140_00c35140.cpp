// CSingleItemTable::GetAt(unsigned long row, unsigned long column) -- the entry; row and column are not read
// Leaf: ?GetAt@CSingleItemTable@@UAEPAUCTableEntry@@KK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35140, 6 bytes, `ret 8`. Slot 6 of table 0x012B504C.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

CTableEntry* CSingleItemTable::GetAt(unsigned long, unsigned long)
{
    return m_pEntry;
}
