// NInventory::CTCInventoryBase::ConfiscateItems(const vector<NInventory::CItem>& items) -- moves every confiscatable stack of `items` into
//   ConfiscatedItems and removes it from the inventory (virtual slot 79, RemoveItemFromInventory(type, count))
// Leaf: ?ConfiscateItems@CTCInventoryBase@NInventory@@MAEXABV?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BFB01, 149 bytes, thiscall `ret 4`. Frame-pointer size TU: optimize("s", on).
// Callees: vector<NInventory::CItem>::reserve 0x005C2013, CTCInventoryItem::IsConfiscatable 0x005D9790 (static __fastcall),
//   vector<NInventory::CItem>::push_back 0x005C2996, virtual slot 79 (+0x13C, RemoveItemFromInventory(long, long)).
// Shape: sizes are the signed element difference (`sub ; cdq ; idiv 14h`) compared unsigned; `items[i]` is STLport `*(begin() + i)`
//   (begin re-read every pass, the byte offset strength-reduced into the dead `items` argument slot).
// Name: Ego_r.pdb + FableWin.pdb ?ConfiscateItems@CTCInventoryBase@NInventory@@MAEXABV?$vector@VCItem@NInventory@@...@Z (protected virtual,
//   slot 85 of the base vftable 0x01253DBC). Self unchanged.
// Full port (agent DEF44, 2026-12-07; DEF43 NAME_FIXES 005c2996, R37-2 narrow debt, F38-2): from the narrow row (a row-local CItemVector
//   model over engine/CItem.h and an 86-slot local CTCInventoryBase) onto engine/NInventory_CTCInventoryBase.h's complete-method model with
//   ConfiscatedItems the shared std::vector<NInventory::CItem> (CONFISCATED; the 0x005BF9B5 push_back macro set): reserve declared by
//   FABLE_RETAIL_STLP_VECTOR, push_back out of line (FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE), the slot-79 call through the declared
//   virtual. The made-up ?reserve@CItemVector@@ / ?push_back@CItemVector@@ calls now bind the targets' selves (0x005C2013 respelt by
//   runs/vr; 0x005C2996 landed by DEF43 runs/ca). Matched on the first compile.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_ISCONFISCATABLE
#include "engine/CTCInventoryItem.h"
#include "engine/NInventory_CTCInventoryBase.h"
namespace NInventory {
void CTCInventoryBase::ConfiscateItems(const std::vector<CItem>& items)
{
    ConfiscatedItems.reserve(ConfiscatedItems.size() + items.size());
    for (unsigned long i = 0; i < items.size(); ++i) {
        const CItem& item = items[i];
        if (CTCInventoryItem::IsConfiscatable(item.ItemType)) {
            ConfiscatedItems.push_back(item);
            RemoveItemFromInventory(item.ItemType, item.NumberOfItems);
        }
    }
}
}
