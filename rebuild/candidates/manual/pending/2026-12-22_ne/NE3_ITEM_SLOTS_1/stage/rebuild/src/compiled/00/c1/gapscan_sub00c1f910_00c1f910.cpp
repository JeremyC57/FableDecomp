// CKeyedListItem::GetTable() -- the table of the item
// Leaf: ?GetTable@CKeyedListItem@@UAEPAVCItemTable@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1F910, 4 bytes. Slot 5 of vtable 0x012B34E0, its only reference.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#include "libpk/CItem.h"

CItemTable* CKeyedListItem::GetTable()
{
    return &m_table;
}
