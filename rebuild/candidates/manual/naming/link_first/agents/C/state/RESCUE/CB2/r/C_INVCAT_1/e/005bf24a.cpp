// CCategory::RemoveSelectedItem() -- take one item out of the selected slot; an emptied slot clears the selection (selection -1, highlight 0); unless the category selects empty slots, a highlight left on an empty slot moves to the next occupied one
// Leaf: ?RemoveSelectedItem@CCategory@NInventory@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BF24A, length 124 bytes; a frame-pointer size TU (`leave`).
// Callees: NInventory::CItem::RemoveItem(long) @ 0x005BF00B, CCategory::GetNextOccupiedSlot @ 0x005BCF61,
// CInventoryCategoryDef virtual slot 1 (+0x04, destroy).
// Shape: `optimize("s", on)`; the `!SelectEmptySlots && slot empty` condition is evaluated while the
// scoped CDefPointer reference is alive, so its result is parked in the frame byte [ebp-1] across the release (the
// zeroed dword at [ebp-8] is the same frame artefact and reproduces from this source).
// Name: Ego_r.pdb and FableWin.pdb.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CCATEGORY_GETNEXTOCCUPIEDSLOT
#define FABLE_RETAIL_CCATEGORY_GETPDEF
#define FABLE_RETAIL_CINVENTORYCATEGORYDEF_PARENTDEF
#define FABLE_RETAIL_CCATEGORY_DESELECTSELECTEDITEM
#define FABLE_RETAIL_CCATEGORY_REMOVESELECTEDITEM
#define FABLE_RETAIL_NINVENTORY_CITEM_REMOVEITEM
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/_quarantine/CInventoryCategoryDef.h"
namespace NInventory {
void CCategory::RemoveSelectedItem()
{
    ItemsInCategory[SelectedItemIndex].RemoveItem(1);
    if (ItemsInCategory[SelectedItemIndex].IsSlotEmpty())
        DeselectSelectedItem();
    if (!GetPDef()->SelectEmptySlots && ItemsInCategory[HighlightedItemIndex].IsSlotEmpty())
        HighlightedItemIndex = GetNextOccupiedSlot(HighlightedItemIndex);
}
}
