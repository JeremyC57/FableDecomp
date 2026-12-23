// CKeyedRowItem::GetTable() -- the table of the item
// Leaf: ?GetTable@CKeyedRowItem@@UAEPAVCItemTable@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1F850, 4 bytes. Slot 5 of vtable 0x012B34BC, its only reference.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#include "libpk/CItem.h"

CItemTable* CKeyedRowItem::GetTable()
{
    return &m_table;
}
