#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CCATEGORY_NONQUESTPERSISTENT
#define FABLE_RETAIL_NINVENTORY_CITEM_QUESTPERSISTENT
#include "engine/NInventory_CTCInventoryBase.h"
namespace NInventory {
void CCategory::RemoveAllNonQuestPersistentItems()
{
    for (unsigned long i = 0; i < ItemsInCategory.size(); ++i) {
        std::vector<CItem>::iterator items = ItemsInCategory.begin();
        if (!items[i].IsSlotEmpty() && !items[i].IsQuestPersistentFlagSet())
            PInventory->RemoveItemFromInventory(ItemsInCategory[i].ItemType, ItemsInCategory[i].NumberOfItems);
    }
}
}
