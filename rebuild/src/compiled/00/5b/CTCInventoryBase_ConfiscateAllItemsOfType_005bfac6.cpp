// NInventory::CTCInventoryBase::ConfiscateAllItemsOfType(long itemType) -- collects every stack of `itemType` into a local
//   vector<NInventory::CItem> and hands it to the virtual ConfiscateItems
// Leaf: ?ConfiscateAllItemsOfType@CTCInventoryBase@NInventory@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BFAC6, 59 bytes, thiscall `ret 4`. Frame-pointer size TU: optimize("s", on).
// Callees: GetAllInventoryItemsOfType(long, vector<CItem>&) const @ 0x005BFA69, virtual slot 85 (+0x154, ConfiscateItems),
//   std::vector<NInventory::CItem>::~vector @ 0x005C1E30.
// Shape: as ConfiscateAllItems (0x005BFA8E): the 12-byte vector local zeroed through `xor eax,eax` + three stores (the inline STLport
//   constructor) and destroyed out of line; the module has no C++ EH, so there is no unwind frame around the local.
// Port (agent DEF43, 2026-12-07; DEF40 / DEF41 NAME_FIXES 005c1e30, DEF42 HELD; T3 nf303): from the stand-in
//   ?ConfiscateAllItemsOfType@CTCInventoryBase_Retail@@QAEXJ@Z onto engine/NInventory_CTCInventoryBase.h's complete-method model (the 0x005BFA8E
//   form) with the vector<CItem> destructor declared as an explicit specialization. The name is Ego_r.pdb + FableWin.pdb
//   ?ConfiscateAllItemsOfType@CTCInventoryBase@NInventory@@QAEXJ@Z (public). The made-up ??1CItemVector@@QAE@XZ and
//   ?GetAllInventoryItemsOfType@CTCInventoryBase_Retail@@ calls now bind the targets' PDB selves.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#include "engine/NInventory_CTCInventoryBase.h"
namespace std {
template<> vector<NInventory::CItem>::~vector();
}
namespace NInventory {
void CTCInventoryBase::ConfiscateAllItemsOfType(long itemType)
{
    std::vector<CItem> items;
    GetAllInventoryItemsOfType(itemType, items);
    ConfiscateItems(items);
}
}
