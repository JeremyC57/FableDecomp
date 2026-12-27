// NInventory::CTCInventoryBase::GetAllNonEmptyInventoryItems(std::vector<NInventory::CItem>& items, bool includeAll) const -- appends every
//   category's non-empty stacks (all of them, or only the ones its item filter accepts) to `items`
// Leaf: ?GetAllNonEmptyInventoryItems@CTCInventoryBase@NInventory@@ABEXAAV?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BFA44, length 37 bytes; size TU. The catalog label "GetAllInventoryItemsOfType"
// is propagated from the twin 0x005BFA69; this body forwards to CCategory::GetAllNonEmptyInventoryItemsInCategory (vector&, bool)
// and ConfiscateAllItems (0x005BFA8E) calls it as (&items, true).
// Callees: CCategory::GetAllNonEmptyInventoryItemsInCategory @ 0x005BF97D (skips empty stacks; with includeAll false it also asks
// CItem @ 0x005BC729 whether the stack qualifies).
// Shape: the two pass-through pushes (`push dword ptr [esp+10h]` twice) keep the source argument order.
// Name: Ego_r.pdb and FableWin.pdb, private const; the landed OnSerialise 0x005BFD5E binds it.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_NONEMPTYITEMS
#include "engine/NInventory_CTCInventoryBase.h"
void NInventory::CTCInventoryBase::GetAllNonEmptyInventoryItems(std::vector<CItem>& items, bool includeAll) const
{
    for (std::vector<CCategory>::const_iterator category = Categories.begin(); category != Categories.end(); ++category)
        category->GetAllNonEmptyInventoryItemsInCategory(items, includeAll);
}
