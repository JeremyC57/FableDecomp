// CTCInventoryWeapons::GetTimeWieldedWeapon(long itemDefIndex) const -- collects the inventory items of a type and returns the first one's
//   per-item TimeWielded (0 when there is no item or no per-item data)
// Leaf: ?GetTimeWieldedWeapon@CTCInventoryWeapons@@QBEJJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C99BE, 63 bytes, thiscall `ret 4`; frame-pointer size-optimised TU.
// Callees: NInventory::CTCInventoryBase::GetAllInventoryItemsOfType(long, vector<CItem>&) const @ 0x005BFA69 (protected const, called on the
//   base), std::vector<NInventory::CItem>::~vector @ 0x005C1E30.
// Shape: the result local is declared first and its zero register (`xor esi,esi`) also zeroes the inline STLport vector constructor's
//   three words; the first item's CCountedPointer<CPerItemData> Data (CItem +8) is compared with that same register, TimeWielded at +0x10;
//   the vector's out-of-line destructor runs before `mov eax,esi`. No C++ EH in the module, so no unwind frame around the local.
// Port (agent DEF43, 2026-12-07; T3 access2 / nf317 / nf321, a ??1CItemVector emitter of nf303): from the stand-in model (local CItem /
//   CPerItemData / CItemVector, CTCInventoryBase_Retail base, non-const self ?GetTimeWieldedWeapon@CTCInventoryWeapons@@QAEJJ@Z) onto
//   engine/CTCInventoryWeapons.h (FABLE_RETAIL_CTCINVENTORYWEAPONS_METHODS: the Ego_r.pdb + FableWin.pdb public const declaration) over
//   engine/NInventory_CTCInventoryBase.h's complete-method model (the 0x005BFA8E form) and NInventory::CPerItemData (PERITEMDATA). The
//   made-up ??1CItemVector@@QAE@XZ and ?GetAllInventoryItemsOfType@CTCInventoryBase_Retail@@QAEXJPAUCItemVector@@@Z calls now bind the
//   targets' PDB / STLport selves.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_PERITEMDATA
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_METHODS
#include "engine/CTCInventoryWeapons.h"
namespace std {
template<> vector<NInventory::CItem>::~vector();
}
long CTCInventoryWeapons::GetTimeWieldedWeapon(long itemDefIndex) const
{
    long timeWielded = 0;
    std::vector<NInventory::CItem> items;
    GetAllInventoryItemsOfType(itemDefIndex, items);
    if (items.begin() != items.end()) {
        const NInventory::CPerItemData* data = items.begin()->PPerItemData.Get();
        if (data != 0)
            timeWielded = data->TimeWielded;
    }
    return timeWielded;
}
