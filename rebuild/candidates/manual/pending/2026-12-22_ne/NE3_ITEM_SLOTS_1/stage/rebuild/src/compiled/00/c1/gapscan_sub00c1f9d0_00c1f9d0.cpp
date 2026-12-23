// CKeyedTableItem::GetTable() -- the table of the item
// Leaf: ?GetTable@CKeyedTableItem@@UAEPAVCItemTable@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1F9D0, 4 bytes. Slot 5 of vtable 0x012B3504, its only reference.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#include "libpk/CItem.h"

CItemTable* CKeyedTableItem::GetTable()
{
    return &m_table;
}
