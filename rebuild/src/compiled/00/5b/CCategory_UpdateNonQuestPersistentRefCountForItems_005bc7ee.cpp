#pragma optimize("s", on)
// Leaf: ?UpdateNonQuestPersistentRefCountForItems@CCategory@NInventory@@QAEX_N@Z
// CCategory::UpdateNonQuestPersistentRefCountForItems(bool) -- updates the non-quest-persistent reference count of every non-empty item stack
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BC7EE, length 72 bytes; size-optimised TU (`push 14h ; pop ecx` divisor, pass-through pushes).
// Callees: CItem::UpdateNonQuestPersistentRefCount(bool) @ 0x005BC70A (landed). The manifest label "SetQuestPersistentFlagForItems" is the sibling body at 0x005BC7A6; only the callee differs.
// Retail CCategory (sizeof 0x2C): engine/CCategory.h is the Ego_r.pdb layout with a 16-byte
// vector<CItem>; the shipped vector is {first, last, end} (12 bytes), so every member after
// ((CItemVector&)ItemsInCategory) sits 4 bytes lower than the header says: +0x14 PDef (CDefPointer<const
// CInventoryCategoryDef>), +0x18 PInventory, +0x1C GlobalDefIndex, +0x20 SelectedItemIndex,
// +0x24 HighlightedItemIndex, +0x28 Selected, +0x29 DisplayItems. The header therefore cannot
// model `this` here; the local CCategory_Retail view below carries the PDB names at the retail offsets.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_SETQUESTPERSISTENT
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_SETQUESTPERSISTENT
#define FABLE_RETAIL_NINVENTORY_CCATEGORY_UPDATENONQUESTPERSISTENTREFCOUNTFORITEMS_ONE
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CItem.h"

struct CItem_Methods : CItem {
    void UpdateNonQuestPersistentRefCount(bool increment);   // 0x005BC70A
};
// Retail std::vector<CItem> (12 bytes). size() is the signed element difference (`sub ; cdq ; idiv 14h`)
// converted to the unsigned size_type; elements are reached through `first`.
struct CItemVector {
    CItem_Methods* first;                        // +0x00
    CItem_Methods* last;                         // +0x04
    CItem_Methods* end_of_storage;               // +0x08
    unsigned long size() const { return (unsigned long)(last - first); }
    bool empty() const { return first == last; }
    CItem_Methods& operator[](unsigned long n) { return first[n]; }
};



void NInventory::CCategory::UpdateNonQuestPersistentRefCountForItems(bool increment)
{
    for (unsigned long i = 0; i < ((CItemVector&)ItemsInCategory).size(); ++i) {
        if (((CItemVector&)ItemsInCategory)[i].NumberOfItems != 0)
            ((CItemVector&)ItemsInCategory)[i].UpdateNonQuestPersistentRefCount(increment);
    }
}