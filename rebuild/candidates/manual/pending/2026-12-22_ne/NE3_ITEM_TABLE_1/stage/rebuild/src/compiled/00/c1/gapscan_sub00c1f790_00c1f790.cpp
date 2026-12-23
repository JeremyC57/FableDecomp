// CKeyedItem::GetTable() -- the table of the item
// Leaf: ?GetTable@CKeyedItem@@UAEPAVCItemTable@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1F790, 4 bytes. Slot 5 of table 0x012B3498.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

CItemTable* CKeyedItem::GetTable()
{
    return &m_table;
}
