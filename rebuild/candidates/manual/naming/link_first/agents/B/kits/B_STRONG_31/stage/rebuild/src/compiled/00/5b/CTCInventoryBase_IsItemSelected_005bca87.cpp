// NInventory::CTCInventoryBase::IsItemSelected(long itemType) const -- whether any category currently has the given item type selected
// Leaf: ?IsItemSelected@CTCInventoryBase@NInventory@@IBE_NJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BCA87, length 71 bytes; size TU (`push 2Ch ; pop ecx` divisor, shared `mov al,1` exit placed last).
// Name: Ego_r.pdb 0x0061F8CD + FableWin.pdb 0x02368039 (protected const); was landed on a local CTCInventoryBase_Retail.
// Callee: CCategory::GetSelectedItem() const 0x005BC99C (the ItemType of the stack at SelectedItemIndex, 0 when none is selected).
// Shape: the selected type is the left operand of `==` (`call ; cmp eax,[esp+10h]`); size() is re-evaluated after every call, but the element pointer is
//   strength-reduced from ONE read of Categories.first (`mov edi,[esi+20h]` before the loop, `add edi,2Ch`): VC7.1 has seen that the getter writes no
//   memory. With the getter only declared it re-reads `first` every iteration (73 v 71).
// TU (strong-copy rows, 2026-12-22): Option S. This file also holds the getter; the row 0x005BC99C includes it. Both PDBs put the two in tc_inventory_base.obj.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_GETSELECTEDITEM
#define FABLE_RETAIL_STLP_VECTOR_INDEX_START
#include "engine/NInventory_CTCInventoryBase.h"

namespace NInventory {
// 0x005BC99C
#pragma auto_inline(off)
long CCategory::GetSelectedItem() const
{
    if (SelectedItemIndex >= 0)
        return ItemsInCategory[SelectedItemIndex].ItemType;
    return 0;
}
#pragma auto_inline(on)

// 0x005BCA87
bool CTCInventoryBase::IsItemSelected(long itemType) const
{
    for (unsigned long i = 0; i < Categories.size(); ++i)
        if (Categories[i].GetSelectedItem() == itemType)
            return true;
    return false;
}
}
