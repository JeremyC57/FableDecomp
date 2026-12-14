// Leaf: ?SetAsSelected@CCategory@NInventory@@QAEX_N@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NINVENTORY_CITEM_GETTERS
#define FABLE_RETAIL_CCATEGORY_SETASSELECTED
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_STLP_VECTOR_INDEX_START
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#include "engine/NInventory_CTCInventoryBase.h"

#pragma optimize("s", on)
void NInventory::CCategory::SetAsSelected(bool selected)
{
    if (selected != Selected) {
        Selected = selected;
        if (selected && !ItemsInCategory.empty() && SelectedItemIndex > -1)
            PInventory->OnItemHighlighted(ItemsInCategory[SelectedItemIndex].GetItemType());
    }
}
