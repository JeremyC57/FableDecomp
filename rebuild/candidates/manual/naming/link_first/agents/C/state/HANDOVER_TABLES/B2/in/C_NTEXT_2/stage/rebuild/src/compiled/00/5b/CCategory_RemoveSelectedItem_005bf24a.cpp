// NInventory::CCategory::RemoveSelectedItem() -- takes one item out of the selected slot; an emptied slot clears the selection; unless the category selects empty slots, a highlight on an empty slot moves to the next occupied one
// Leaf: ?RemoveSelectedItem@CCategory@NInventory@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BF24A, 124 bytes; size-optimised TU with a frame pointer (`leave`).
// Callees: NInventory::CItem::RemoveItem 0x005BF00B, NInventory::CCategory::GetNextOccupiedSlot 0x005BCF61.
// Shape: the last condition is evaluated while the counted copy of PDef lives; its result waits in [ebp-1] for the release.
#pragma optimize("s", on)
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_REMOVESELECTEDITEM
#define FABLE_RETAIL_CCATEGORY_GETNEXTOCCUPIEDSLOT
#define FABLE_RETAIL_CCATEGORY_DESELECTSELECTEDITEM
#define FABLE_RETAIL_CCATEGORY_GETPDEF
#define FABLE_RETAIL_CINVENTORYCATEGORYDEF_PARENTDEF
#define FABLE_RETAIL_NINVENTORY_CITEM_REMOVEITEM
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/_quarantine/CInventoryCategoryDef.h"
namespace NInventory {
void CCategory::RemoveSelectedItem()
{
    ItemsInCategory[SelectedItemIndex].RemoveItem(1);
    if (ItemsInCategory[SelectedItemIndex].NumberOfItems == 0)
        DeselectSelectedItem();
    if (!GetPDef()->SelectEmptySlots && ItemsInCategory[HighlightedItemIndex].NumberOfItems == 0)
        HighlightedItemIndex = GetNextOccupiedSlot(HighlightedItemIndex);
}
}
