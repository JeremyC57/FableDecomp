// CHashedListItem::Detach(CItemDispatcher* dispatcher) -- take the item out of the dispatcher's name-hash index
// Leaf: ?Detach@CHashedListItem@@UAEXPAUCItemDispatcher@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1FBC0, 19 bytes. Slot 7 of vtable 0x012B354C, which CNamedListItem (0x012B35B8) inherits.
// Callee: PKCTRList<CItem>::Remove (slot 8) of the index at +0x10, a tail call.
// Name: descriptive (libpk has no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d).
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#include "libpk/CItem.h"

void CHashedListItem::Detach(CItemDispatcher* dispatcher)
{
    dispatcher->m_names.Remove(this);
}
