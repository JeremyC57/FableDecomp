// CHashedRowItem::Attach(CItemDispatcher* dispatcher) -- add the item to the dispatcher's name-hash index
// Leaf: ?Attach@CHashedRowItem@@UAEXPAUCItemDispatcher@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1FAC0, 19 bytes. Slot 6 of vtable 0x012B3528, which CNamedRowItem (0x012B3594) inherits.
// Callee: PKCTRList<CItem>::Add (slot 9) of the index at +0x10, a tail call.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#include "libpk/CItem.h"

void CHashedRowItem::Attach(CItemDispatcher* dispatcher)
{
    dispatcher->m_names.Add(this);
}
