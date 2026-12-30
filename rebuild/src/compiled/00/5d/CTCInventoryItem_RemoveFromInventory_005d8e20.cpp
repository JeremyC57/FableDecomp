// CTCInventoryItem::RemoveFromInventory() -- takes the item's thing out of the inventory it lies in
// Leaf: ?RemoveFromInventory@CTCInventoryItem@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005D8E20.
// Callee: NInventory::CTCInventoryBase::RemoveItemFromInventory(CThing&) 0x005BC499.
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_FRIEND_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_GIVE_ITEM_ACTION_PASS26
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CTCInventoryItem.h"
void CTCInventoryItem::RemoveFromInventory()
{
    if (PInventory) {
        PInventory->RemoveItemFromInventory(*ParentThing);
        PInventory = 0;
    }
}
