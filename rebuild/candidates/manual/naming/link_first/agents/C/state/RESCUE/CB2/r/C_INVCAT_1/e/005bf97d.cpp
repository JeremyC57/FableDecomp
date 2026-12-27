// CCategory::GetAllNonEmptyInventoryItemsInCategory(std::vector<CItem>&, bool) const -- copies every non-empty stack into the caller's vector; unless the flag says to take all of them only quest-persistent stacks are copied
// Leaf: ?GetAllNonEmptyInventoryItemsInCategory@CCategory@NInventory@@QBEXAAV?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BF97D, length 56 bytes; size-optimised TU (`push 14h ; pop ecx` divisor, pass-through pushes).
// Callees: CItem::IsQuestPersistent @ 0x005BC729, vector<CItem>::push_back @ 0x005C2996.
// Name: Ego_r.pdb and FableWin.pdb.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_NONEMPTYITEMS
#define FABLE_RETAIL_NINVENTORY_CITEM_QUESTPERSISTENT
#include "engine/NInventory_CTCInventoryBase.h"
namespace NInventory {
void CCategory::GetAllNonEmptyInventoryItemsInCategory(std::vector<CItem>& items, bool includeNonQuestPersistent) const
{
    for (std::vector<CItem>::const_iterator item = ItemsInCategory.begin(); item < ItemsInCategory.end(); ++item) {
        if (!item->IsSlotEmpty()) {
            if (includeNonQuestPersistent || item->IsQuestPersistent())
                items.push_back(*item);
        }
    }
}
}
