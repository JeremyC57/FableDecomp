// CKeyedListItem::Validate() -- let the item's table check itself
// Leaf: ?Validate@CKeyedListItem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1F930, 12 bytes. Slot 3 of vtable 0x012B34E0, its only reference.
// Callees: GetTable (slot 5), then CItemTable::Validate 0x00C348F0 (slot 9 of the table), a tail call.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#include "libpk/CItem.h"

void CKeyedListItem::Validate()
{
    GetTable()->Validate();
}
