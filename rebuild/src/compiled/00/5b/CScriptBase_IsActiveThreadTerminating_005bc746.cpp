// NInventory::CItem::IsQuestPersistentFlagSet() const -- the quest flag of the item's own data; an item without own data counts as persistent
// Leaf: ?IsQuestPersistentFlagSet@CItem@NInventory@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BC746, 14 bytes.
// Name: Ego_r.pdb and FableWin.pdb. Ego_r's tc_inventory_base.obj has the CItem functions in retail's order and sizes: UpdateNonQuestPersistentRefCount
//   (31 bytes, 0x005BC70A), IsQuestPersistent (29, 0x005BC729), this one (14). The only caller is CCategory::RemoveAllNonQuestPersistentItems 0x005BC836.
//   The old name CScriptBase::IsActiveThreadTerminating came from another function with the same bytes.
#define FABLE_RETAIL_NINVENTORY_CITEM_QUESTFLAG
#include "engine/CItem.h"

bool NInventory::CItem::IsQuestPersistentFlagSet() const
{
    if (PPerItemData_Data)
        return PPerItemData_Data->QuestPersistent;
    return true;
}
