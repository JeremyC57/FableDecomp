// CCategory::UpdateNonQuestPersistentRefCountForItems(bool) -- updates the non-quest-persistent reference count of every non-empty item stack
// Leaf: ?UpdateNonQuestPersistentRefCountForItems@CCategory@NInventory@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BC7EE, length 72 bytes; size-optimised TU (`push 14h ; pop ecx` divisor, pass-through pushes).
// Callees: CItem::UpdateNonQuestPersistentRefCount(bool) @ 0x005BC70A. SetQuestPersistentFlagForItems is the sibling body at 0x005BC7A6; only
//   the callee differs.
// Name: Ego_r.pdb and FableWin.pdb.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_NONQUESTPERSISTENT
#define FABLE_RETAIL_NINVENTORY_CITEM_QUESTPERSISTENT
#include "engine/NInventory_CTCInventoryBase.h"
namespace NInventory {
void CCategory::UpdateNonQuestPersistentRefCountForItems(bool increment)
{
    for (unsigned long i = 0; i < ItemsInCategory.size(); ++i) {
        if (!ItemsInCategory[i].IsSlotEmpty())
            ItemsInCategory[i].UpdateNonQuestPersistentRefCount(increment);
    }
}
}
