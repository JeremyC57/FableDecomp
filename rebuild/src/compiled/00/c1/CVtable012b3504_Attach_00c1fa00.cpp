// CKeyedTableItem::Attach(CItemDispatcher* dispatcher) -- add the item to the dispatcher's own list of long ids
// Leaf: ?Attach@CKeyedTableItem@@UAEXPAUCItemDispatcher@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1FA00, 15 bytes. Slot 6 of vtable 0x012B3504, its only reference.
// Callee: PKCTRList<CItem>::Add (slot 9) of the dispatcher itself, a tail call.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#include "libpk/CItem.h"

void CKeyedTableItem::Attach(CItemDispatcher* dispatcher)
{
    dispatcher->Add(this);
}
