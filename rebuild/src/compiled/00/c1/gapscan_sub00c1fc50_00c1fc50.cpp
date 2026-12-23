// CHashedTableItem::GetTable() -- the table of the item
// Leaf: ?GetTable@CHashedTableItem@@UAEPAVCItemTable@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1FC50, 4 bytes. Slot 5 of vtable 0x012B3570, which CNamedTableItem (0x012B35DC) inherits.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#include "libpk/CItem.h"

CItemTable* CHashedTableItem::GetTable()
{
    return &m_table;
}
