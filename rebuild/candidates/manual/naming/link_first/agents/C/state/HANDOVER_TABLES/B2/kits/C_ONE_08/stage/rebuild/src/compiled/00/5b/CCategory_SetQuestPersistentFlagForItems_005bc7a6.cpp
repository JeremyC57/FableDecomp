// CCategory::SetQuestPersistentFlagForItems(bool) -- sets the quest-persistent flag on every non-empty item stack of the category
// Leaf: ?SetQuestPersistentFlagForItems@CCategory@NInventory@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BC7A6, length 72 bytes; size-optimised TU (`push 14h ; pop ecx` divisor, pass-through pushes).
// Callees: CItem::SetQuestPersistentFlag(bool) @ 0x005BC6F9 (landed).
// Layout: engine/CCategory.h (retail sizeof 0x2C).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_SETQUESTPERSISTENT
#define FABLE_RETAIL_NINVENTORY_CITEM_QUESTPERSISTENT_ONE
#include "engine/NInventory_CTCInventoryBase.h"

void NInventory::CCategory::SetQuestPersistentFlagForItems(bool flag)
{
    for (unsigned long i = 0; i < ItemsInCategory.size(); ++i) {
        if (!ItemsInCategory[i].IsSlotEmpty())
            ItemsInCategory[i].SetQuestPersistentFlag(flag);
    }
}
