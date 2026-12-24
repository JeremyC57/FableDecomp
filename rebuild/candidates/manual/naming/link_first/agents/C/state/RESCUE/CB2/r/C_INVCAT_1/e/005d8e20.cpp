// CTCInventoryItem::RemoveFromInventory() -- takes the item's thing out of its inventory and forgets the inventory
// Leaf: ?RemoveFromInventory@CTCInventoryItem@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005D8E20. Callee: CTCInventoryBase::RemoveItemFromInventory(CThing&) 0x005BC499 (protected).
// Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_GIVE_ITEM_ACTION_PASS26
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_ITEM_FRIEND
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CTCInventoryItem.h"
void CTCInventoryItem::RemoveFromInventory()
{
    if (PInventory) {
        PInventory->RemoveItemFromInventory(*ParentThing);
        PInventory = 0;
    }
}
