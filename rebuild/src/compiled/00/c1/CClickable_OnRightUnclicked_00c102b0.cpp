// CItemDispatcher::ValidateAllItems() -- every item's table checks itself: one visitor goes over the dispatcher's own list, another over its name-hash index
// Leaf: ?ValidateAllItems@CItemDispatcher@@QAEXXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C102B0, 98 bytes, thiscall, plain `ret`. No code or table in Fable.exe refers to it.
// Identity: descriptive, libpk has no PDB or RTTI. It stands between CItemDispatcher::Find 0x00C101D0 and CItemDispatcher::RunAllItems 0x00C10400 and has that
//   class's layout: a list at +0x00 and one at +0x10 (libpk/CItem.h). Both visitors (tables 0x012B262C and 0x012B2634) call slot 3 of each item, which is
//   Validate in the item classes: GetTable()->Validate(). Kit NE3_VALIDATE_ITEMS_1 respelt it from CClickable::OnRightUnclicked, a propagated label.
// Callees: PKCTRList::ForEach (slot 10, +0x28) of each list.
// Shape: the visitors have no members and live to the end, so the EH state goes from 0 to 1; the unwind funclets are 0x01211343 and 0x0121134B.
// TU: the unit also emits, pick-any, the visitors' destructors 0x00C107A0 and 0x00C107D0 and their scalar deleting destructors 0x00C107E0 and 0x00C10800;
//   those four rows are Option S thin rows of this one.
#define FABLE_RETAIL_CITEMVISITOR_VALIDATE
#include "engine/CItemVisitor.h"   // CItemVisitor and the visitors built on it (descriptive libpk model)
#include "libpk/CItemList.h"       // CItemDispatcher and its two lists

void CItemDispatcher::ValidateAllItems()
{
    CValidateKeyedItems keyed;
    m_items.ForEach(&keyed);
    CValidateHashedItems hashed;
    m_names.ForEach(&hashed);
}
