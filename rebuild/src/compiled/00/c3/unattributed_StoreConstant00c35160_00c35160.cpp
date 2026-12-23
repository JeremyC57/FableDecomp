// CSingleItemTable::Remove(unsigned long row, unsigned long column) -- clears the entry; row and column are not read
// Leaf: ?Remove@CSingleItemTable@@UAEXKK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35160, 10 bytes, `ret 8`. Slot 8 of table 0x012B504C.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

void CSingleItemTable::Remove(unsigned long, unsigned long)
{
    m_pEntry = 0;
}
