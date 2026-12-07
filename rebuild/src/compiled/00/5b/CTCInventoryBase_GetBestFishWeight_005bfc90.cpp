// NInventory::CTCInventoryBase::GetBestFishWeight(long fishType) const -- returns the best recorded weight of the first stack of `fishType`
//   (its per-item data's BestFishWeight), or 0 when there is none
// Leaf: ?GetBestFishWeight@CTCInventoryBase@NInventory@@QBEMJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BFC90, 73 bytes, thiscall `ret 4`; frame-pointer size-optimised TU (`and dword ptr [..],0`
//   zero stores of the inline STLport vector constructor).
// Callees: GetAllInventoryItemsOfType(long, vector<CItem>&) const @ 0x005BFA69, std::vector<NInventory::CItem>::~vector @ 0x005C1E30.
// Shape: the float result is a named local; VC homes it in the dead `fishType` argument slot (`[ebp+8]`) across the vector destructor and
//   copies the member with integer moves; the else arm is a literal `fldz`. The module has no C++ EH, so no unwind frame around the local.
// Port (agent DEF43, 2026-12-07; DEF42 HELD, a ??1CItemVector emitter): from the stand-in ?GetBestFishWeight@CTCInventoryBase_Retail@@QAEMJ@Z
//   onto engine/NInventory_CTCInventoryBase.h's complete-method model (the 0x005BFA8E form: ORIGINAL_COMPLETE_METHODS_PASS22, CONFISCATED,
//   the vector<CItem> destructor declared as an explicit specialization) and NInventory::CPerItemData (PERITEMDATA: BestFishWeight +0x20).
//   The name is Ego_r.pdb + FableWin.pdb ?GetBestFishWeight@CTCInventoryBase@NInventory@@QBEMJ@Z (public const). The made-up
//   ??1CItemVector@@QAE@XZ and ?GetAllInventoryItemsOfType@CTCInventoryBase_Retail@@ calls now bind the targets' PDB selves.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_PERITEMDATA
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#include "engine/NInventory_CTCInventoryBase.h"
namespace std {
template<> vector<NInventory::CItem>::~vector();
}
namespace NInventory {
float CTCInventoryBase::GetBestFishWeight(long fishType) const
{
    std::vector<CItem> items;
    GetAllInventoryItemsOfType(fishType, items);
    float best;
    if (items.begin() != items.end() && items.begin()->PPerItemData.Get() != 0)
        best = items.begin()->PPerItemData.Get()->BestFishWeight;
    else
        best = 0.0f;
    return best;
}
}
