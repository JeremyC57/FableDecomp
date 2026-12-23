// CHashedItem::GetTable() -- the table of the item
// Leaf: ?GetTable@CHashedItem@@UAEPAVCItemTable@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1F6B0, 4 bytes. Slot 5 of table 0x012B3474.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

CItemTable* CHashedItem::GetTable()
{
    return &m_table;
}
