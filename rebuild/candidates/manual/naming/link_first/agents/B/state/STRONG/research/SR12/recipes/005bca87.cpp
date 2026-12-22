// Leaf: ?IsItemSelected@CTCInventoryBase@NInventory@@IBE_NJ@Z
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_GETSELECTEDITEM
#define FABLE_RETAIL_STLP_VECTOR_INDEX_START
#include "engine/NInventory_CTCInventoryBase.h"

namespace NInventory {
// 0x005BC99C
#pragma auto_inline(off)
long CCategory::GetSelectedItem() const
{
    if (SelectedItemIndex >= 0)
        return ItemsInCategory[SelectedItemIndex].ItemType;
    return 0;
}
#pragma auto_inline(on)

// 0x005BCA87
bool CTCInventoryBase::IsItemSelected(long itemType) const
{
    for (unsigned long i = 0; i < Categories.size(); ++i)
        if (Categories[i].GetSelectedItem() == itemType)
            return true;
    return false;
}
}
