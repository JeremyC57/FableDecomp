// NInventory::CCategory::GetHighlightedItem() const -- the definition index of the highlighted item, 0 without one
// Leaf: ?GetHighlightedItem@CCategory@NInventory@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BC988.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_GETHIGHLIGHTEDITEM
#include "engine/NInventory_CTCInventoryBase.h"

long NInventory::CCategory::GetHighlightedItem() const
{
    if (HighlightedItemIndex >= 0)
        return ItemsInCategory[HighlightedItemIndex].ItemType;
    return 0;
}
