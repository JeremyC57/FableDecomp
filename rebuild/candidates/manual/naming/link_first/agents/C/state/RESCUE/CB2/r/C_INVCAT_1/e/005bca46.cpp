// CTCInventoryBase::UpdateNonQuestPersistentRefCountForItems(bool) -- updates the non-quest-persistent reference counts of the items of every category
// Leaf: ?UpdateNonQuestPersistentRefCountForItems@CTCInventoryBase@NInventory@@IAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BCA46, length 65 bytes.
// Callees: CCategory::UpdateNonQuestPersistentRefCountForItems(bool) @ 0x005BC7EE, once per category. Callers: 0x005BCF53 and 0x005BCF5B.
// Pragma: optimize("s", on) -- size TU (`push 2Ch ; pop ecx` divisor, pass-through `push [esp+10h]`).
// Shape: the callee writes memory, so the category count is re-evaluated after every call and `this`
//        stays in esi (compare CTCInventoryBase::OnKill 0x005BC9C8).
// Name: Ego_r.pdb and FableWin.pdb.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CCATEGORY_NONQUESTPERSISTENT
#include "engine/NInventory_CTCInventoryBase.h"
namespace NInventory {
void CTCInventoryBase::UpdateNonQuestPersistentRefCountForItems(bool increment)
{
    for (unsigned long i = 0; i < Categories.size(); ++i)
        Categories[i].UpdateNonQuestPersistentRefCountForItems(increment);
}
}
