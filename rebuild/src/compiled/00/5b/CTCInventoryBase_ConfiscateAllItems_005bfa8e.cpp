// NInventory::CTCInventoryBase::ConfiscateAllItems() -- collects every non-empty item stack into a local vector<NInventory::CItem> and hands it
//   to the virtual ConfiscateItems
// Leaf: ?ConfiscateAllItems@CTCInventoryBase@NInventory@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BFA8E, length 56 bytes. Frame-pointer size TU: optimize("s", on).
// Callees: GetAllNonEmptyInventoryItems(vector<CItem>&, bool) const @ 0x005BFA44 (with true), virtual slot 85 (+0x154, ConfiscateItems),
//   std::vector<NInventory::CItem>::~vector @ 0x005C1E30.
// Shape: the 12-byte vector local is zeroed through `xor eax,eax` + three stores (the inline STLport constructor) and destroyed out of line;
//   the module has no C++ EH, so there is no unwind frame around the local.
// Port (agent DEF40, 2026-12-07; DEF39 NAME_FIXES / HELD): onto engine/NInventory_CTCInventoryBase.h's complete-method model
//   (FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22, the landed 0x005BF91A / 0x005BFD5E form) with the vector<CItem> destructor
//   declared as an explicit specialization (out of line at 0x005C1E30, as OnSerialise 0x005BFD5E). The self was the stand-in
//   ?ConfiscateAllItems@CTCInventoryBase_Retail@@QAEXXZ; the name is Ego_r.pdb + FableWin.pdb ?ConfiscateAllItems@CTCInventoryBase@NInventory@@QAEXXZ.
//   The made-up ?GetAllNonEmptyInventoryItems@CTCInventoryBase_Retail@@QAEXAAUCItemVector@@_N@Z and ??1CItemVector@@QAE@XZ binders go: the
//   calls now bind the targets' PDB selves.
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
void CTCInventoryBase::ConfiscateAllItems()
{
    std::vector<CItem> items;
    GetAllNonEmptyInventoryItems(items, true);
    ConfiscateItems(items);
}
}
