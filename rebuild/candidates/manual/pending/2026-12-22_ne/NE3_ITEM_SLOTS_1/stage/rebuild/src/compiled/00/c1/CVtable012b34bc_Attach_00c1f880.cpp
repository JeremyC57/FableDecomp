// CKeyedRowItem::Attach(CItemDispatcher* dispatcher) -- add the item to the dispatcher's own list of long ids
// Leaf: ?Attach@CKeyedRowItem@@UAEXPAUCItemDispatcher@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1F880, 15 bytes. Slot 6 of vtable 0x012B34BC, its only reference.
// Callee: PKCTRList<CItem>::Add (slot 9) of the dispatcher itself, a tail call.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#include "libpk/CItem.h"

void CKeyedRowItem::Attach(CItemDispatcher* dispatcher)
{
    dispatcher->Add(this);
}
