// NInventory::CTCInventoryBase::GetAllInventoryItemsOfType(long itemType, std::vector<NInventory::CItem>& items) const -- appends every
//   category's stacks of `itemType` to `items`
// Leaf: ?GetAllInventoryItemsOfType@CTCInventoryBase@NInventory@@IBEXJAAV?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BFA69, 37 bytes, thiscall `ret 8`; size-optimised TU.
// Callee: NInventory::CCategory::GetAllInventoryItemsOfTypeInCategory(long, vector<CItem>&) const @ 0x005BF9B5, per 44-byte category of
//   Categories (+0x20 / +0x24). Callers: ConfiscateAllItemsOfType 0x005BFAC6, GetBestFishWeight 0x005BFC90, CTCInventoryWeapons::
//   GetTimeWieldedWeapon 0x005C99BE.
// Port (agent DEF43, 2026-12-07; DEF42 HELD): from the stand-in ?GetAllInventoryItemsOfType@CTCInventoryBase_Retail@@QAEXJAAUCItemVector@@@Z
//   onto engine/NInventory_CTCInventoryBase.h's complete-method model (FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22, the
//   0x005BFA8E form), which declares the Ego_r.pdb + FableWin.pdb spelling: protected const (IBE). The made-up
//   ?GetAllInventoryItemsOfTypeInCategory@CCategory_Retail@@ binder goes: the call binds 0x005BF9B5's PDB self (CCategory.h opt-in
//   FABLE_RETAIL_CCATEGORY_ITEMSOFTYPE).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_ITEMSOFTYPE
#include "engine/NInventory_CTCInventoryBase.h"

namespace NInventory {
void CTCInventoryBase::GetAllInventoryItemsOfType(long itemType, std::vector<CItem>& items) const
{
    for (std::vector<CCategory>::const_iterator it = Categories.begin(); it != Categories.end(); ++it)
        it->GetAllInventoryItemsOfTypeInCategory(itemType, items);
}
}
