// CValidateKeyedItems::Visit(CListItem* item) -- the item's table checks itself
// Leaf: ?Visit@CValidateKeyedItems@@UAEXPAUCListItem@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C10790, 12 bytes, thiscall, `ret 4`; `this` is not used.
// Identity: slot 0 of vtable 0x012B262C, its only reference; CItemDispatcher::ValidateAllItems 0x00C102B0 builds that visitor and passes it over
//   the dispatcher's own list (long-id items). Slot 3 (+0x0c) of an item is Validate (libpk/CItem.h). libpk has no PDB or RTTI: the names are
//   descriptive. Kit NE3_VALIDATE_ITEMS_1 respelt it from the free function CallSlot3_00c10790.
// Shape: the visitor base takes the item as CListItem*, the landed spelling; the items of these lists are CItem.
#define FABLE_RETAIL_CITEMVISITOR_VALIDATE
#include "engine/CItemVisitor.h"   // CItemVisitor and the visitors built on it (descriptive libpk model)
#include "libpk/CItem.h"

void CValidateKeyedItems::Visit(CListItem* item)
{
    reinterpret_cast<CItem*>(item)->Validate();
}
