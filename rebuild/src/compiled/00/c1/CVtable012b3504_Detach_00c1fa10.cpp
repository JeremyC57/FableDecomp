// CKeyedTableItem::Detach(CItemDispatcher* dispatcher) -- take the item out of the dispatcher's own list of long ids
// Leaf: ?Detach@CKeyedTableItem@@UAEXPAUCItemDispatcher@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1FA10, 15 bytes. Slot 7 of vtable 0x012B3504, its only reference.
// Callee: PKCTRList<CItem>::Remove (slot 8) of the dispatcher itself, a tail call.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#include "libpk/CItem.h"

void CKeyedTableItem::Detach(CItemDispatcher* dispatcher)
{
    dispatcher->Remove(this);
}
