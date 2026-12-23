// CHashedRowItem::GetTable() -- the table of the item
// Leaf: ?GetTable@CHashedRowItem@@UAEPAVCItemTable@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1FA90, 4 bytes. Slot 5 of vtable 0x012B3528, which CNamedRowItem (0x012B3594) inherits.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#include "libpk/CItem.h"

CItemTable* CHashedRowItem::GetTable()
{
    return &m_table;
}
