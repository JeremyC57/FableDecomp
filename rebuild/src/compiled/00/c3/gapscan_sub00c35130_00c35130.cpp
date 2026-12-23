// CSingleItemTable::GetRowCount() -- 1 when the entry is set, else 0
// Leaf: ?GetRowCount@CSingleItemTable@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35130, 11 bytes. Slot 5 of table 0x012B504C.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

unsigned long CSingleItemTable::GetRowCount()
{
    return m_pEntry != 0;
}
