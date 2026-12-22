// NInventory::CTCInventoryBase::SetQuestPersistentFlagForItems(bool) -- sets the quest-persistent flag on the items of every category
// Leaf: ?SetQuestPersistentFlagForItems@CTCInventoryBase@NInventory@@IAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BCA05.
// Name: Ego_r.pdb 0x0061F84B (65 bytes) + FableWin.pdb 0x02366BB5 (protected). Was the local class CTCInventoryBase_Retail.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_SETQUESTPERSISTENT
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_SETQUESTPERSISTENT
#include "engine/NInventory_CTCInventoryBase.h"
namespace NInventory {
void CTCInventoryBase::SetQuestPersistentFlagForItems(bool flag)
{
    for (unsigned long i = 0; i < Categories.size(); ++i)
        Categories[i].SetQuestPersistentFlagForItems(flag);
}
}
