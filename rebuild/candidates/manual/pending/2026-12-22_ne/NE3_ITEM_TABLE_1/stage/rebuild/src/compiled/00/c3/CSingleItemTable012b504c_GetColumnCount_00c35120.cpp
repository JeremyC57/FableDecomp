// CSingleItemTable::GetColumnCount(unsigned long row) -- 1 when the entry is set, else 0; the row is not read
// Leaf: ?GetColumnCount@CSingleItemTable@@UAEKK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35120, 13 bytes, `ret 4`. Slot 4 of table 0x012B504C.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

unsigned long CSingleItemTable::GetColumnCount(unsigned long)
{
    return m_pEntry != 0;
}
