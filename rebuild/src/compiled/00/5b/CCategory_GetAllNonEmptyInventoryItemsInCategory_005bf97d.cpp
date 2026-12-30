// CCategory::GetAllNonEmptyInventoryItemsInCategory(std::vector<CItem>&, bool) -- copies every non-empty stack into the caller's vector; unless the flag says to take all of them only quest-persistent stacks are copied
// Leaf: ?GetAllNonEmptyInventoryItemsInCategory@CCategory@NInventory@@QBEXAAV?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BF97D, length 56 bytes; size-optimised TU (`push 14h ; pop ecx` divisor, pass-through pushes).
// Callees: CItem::IsQuestPersistent @ 0x005BC729 (landed), vector<CItem>::push_back @ 0x005C2996 (__fastcall on the output vector, const reference to the item).
// Layout: engine/CCategory.h (retail sizeof 0x2C).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_GETALLNONEMPTYINVENTORYITEMSINCATEGORY_ONE
#define FABLE_RETAIL_NINVENTORY_CITEM_QUESTPERSISTENT_ONE
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#include "engine/NInventory_CTCInventoryBase.h"

void NInventory::CCategory::GetAllNonEmptyInventoryItemsInCategory(std::vector<CItem>& items, bool includeAll) const
{
    for (std::vector<CItem>::const_iterator it = ItemsInCategory.begin(); it < ItemsInCategory.end(); ++it) {
        if (!it->IsSlotEmpty()) {
            if (includeAll || it->IsQuestPersistent())
                items.push_back(*it);
        }
    }
}
