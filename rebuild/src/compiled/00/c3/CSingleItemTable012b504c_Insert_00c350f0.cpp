// CSingleItemTable::Insert(unsigned long row, CTableEntry* entry) -- only row 0 exists (-2 otherwise), an occupied table refuses (-1), else the entry is stored (0)
// Leaf: ?Insert@CSingleItemTable@@UAEJKPAUCTableEntry@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C350F0, 41 bytes, `ret 8`. Slot 3 of table 0x012B504C.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

long CSingleItemTable::Insert(unsigned long row, CTableEntry* entry)
{
    if (row > 0)
        return -2;
    if (m_pEntry)
        return -1;
    m_pEntry = entry;
    return 0;
}
