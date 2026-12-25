// NInventory::CItem::SetQuestPersistentFlag(bool flag) -- sets the quest flag of the item's own data, if it has any
// Leaf: ?SetQuestPersistentFlag@CItem@NInventory@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BC6F9. Only caller: CCategory::SetQuestPersistentFlagForItems 0x005BC7A6.
// Name: Ego_r.pdb and FableWin.pdb.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_PERITEMDATA
#define FABLE_RETAIL_NINVENTORY_CITEM_QUESTPERSISTENT
#include "engine/NInventory_CTCInventoryBase.h"
namespace NInventory {
void CItem::SetQuestPersistentFlag(bool flag)
{
    if (PPerItemData.Get())
        PPerItemData.Get()->QuestPersistent = flag;
}
}
