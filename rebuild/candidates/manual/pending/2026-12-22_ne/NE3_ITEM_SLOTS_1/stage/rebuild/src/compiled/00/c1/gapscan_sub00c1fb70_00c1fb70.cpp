// CHashedListItem::GetTable() -- the table of the item
// Leaf: ?GetTable@CHashedListItem@@UAEPAVCItemTable@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1FB70, 4 bytes. Slot 5 of vtable 0x012B354C, which CNamedListItem (0x012B35B8) inherits.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#include "libpk/CItem.h"

CItemTable* CHashedListItem::GetTable()
{
    return &m_table;
}
