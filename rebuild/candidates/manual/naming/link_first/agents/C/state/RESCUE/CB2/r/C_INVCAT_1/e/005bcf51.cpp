// CTCInventoryBase::IncrementQuestPersistentRefCountForNonPersistentItems() -- counts up the quest references of the items that are not quest-persistent
// Leaf: ?IncrementQuestPersistentRefCountForNonPersistentItems@CTCInventoryBase@NInventory@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BCF51. Callee 0x005BCA46; caller CWorld::AutoSaveCheckPoint 0x004A0BB0.
// Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#include "engine/NInventory_CTCInventoryBase.h"
namespace NInventory {
void CTCInventoryBase::IncrementQuestPersistentRefCountForNonPersistentItems()
{
    UpdateNonQuestPersistentRefCountForItems(true);
}
}
