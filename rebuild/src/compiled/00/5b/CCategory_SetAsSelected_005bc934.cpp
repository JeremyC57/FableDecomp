//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CCategory::SetAsSelected(bool) -- records the selection state and, when becoming selected with a valid selected slot, tells the inventory (virtual slot 36) which item type was selected
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x005BC934, length 59 bytes; size-optimised TU (`push 14h ; pop ecx` divisor, pass-through pushes).
//   Callees: CTCInventoryBase virtual slot 36 (+0x90) with the selected item's ItemType.
//   Retail CCategory (sizeof 0x2C): engine/CCategory.h is the Ego_r.pdb layout with a 16-byte
//   vector<CItem>; the shipped vector is {first, last, end} (12 bytes), so every member after
//   ItemsInCategory sits 4 bytes lower than the header says: +0x14 PDef (CDefPointer<const
//   CInventoryCategoryDef>), +0x18 PInventory, +0x1C GlobalDefIndex, +0x20 SelectedItemIndex,
//   +0x24 HighlightedItemIndex, +0x28 Selected, +0x29 DisplayItems. The header therefore cannot
//   model `this` here; the local NInventory::CCategory view below carries the PDB names at the retail offsets.
//   Retail std::vector<CItem> (12 bytes). size() is the signed element difference (`sub ; cdq ; idiv 14h`)
//   converted to the unsigned size_type; elements are reached through `first`.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/005bc934 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetAsSelected@CCategory@NInventory@@QAEX_N@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NINVENTORY_CITEM_GETTERS
#define FABLE_RETAIL_CCATEGORY_SETASSELECTED
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_STLP_VECTOR_INDEX_START
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#include "engine/NInventory_CTCInventoryBase.h"

#pragma optimize("s", on)
void NInventory::CCategory::SetAsSelected(bool selected)
{
    if (selected != Selected) {
        Selected = selected;
        if (selected && !ItemsInCategory.empty() && SelectedItemIndex > -1)
            PInventory->OnItemHighlighted(ItemsInCategory[SelectedItemIndex].GetItemType());
    }
}
