// CCategory::OnKill() and CTCInventoryBase::OnKill() -- the inventory is marked as dying and the kill goes on to every category; the per-item hook is inline and empty in the
// Leaf: ?OnKill@CTCInventoryBase@NInventory@@UAEXXZ
//   shipped build, so only the counting loop over the category's items remains (virtual, NInventory::CTCInventoryBase vtable 0x01253DBC slot 14)
// Retail: Fable.exe (TLC, VC7.1): CCategory::OnKill @ 0x005BC754, 39 bytes; CTCInventoryBase::OnKill @ 0x005BC9C8, 61 bytes.
// One unit: the category count is computed ONCE and `this` is dropped (ecx reused for the element). VC7.1 knows that the callee, defined EARLIER IN
//   THE SAME TU, writes no memory, so Categories cannot change across the calls. With CCategory::OnKill only declared the loop re-reads Categories
//   each iteration and keeps `this`. The row 0x005BC754 includes this unit.
// Slot 14 is OnKill across the CTCBase family (rtti-vtables.tsv), and the byte store is Dying (Ego_r.pdb +0x90, retail +0x88).
// Pragma: optimize("s", on) -- size TU (`push 14h ; pop edi` and `push 2Ch ; pop esi` divisors).
// Shape of CCategory::OnKill: VC7.1 keeps an empty loop: the entry test computes size(), the loop-invariant size() is hoisted into the preheader
//   (computed a second time, with `ecx` reused for the divisor) and the body is `inc ; cmp ; jb`.
// Name: Ego_r.pdb and FableWin.pdb.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CCATEGORY_ONKILL
#define FABLE_RETAIL_NINVENTORY_CITEM_ONKILL
#include "engine/NInventory_CTCInventoryBase.h"
namespace NInventory {
void CCategory::OnKill()
{
    for (unsigned long i = 0; i < ItemsInCategory.size(); ++i)
        ItemsInCategory[i].OnKill();
}
void CTCInventoryBase::OnKill()
{
    Dying = true;
    for (unsigned long i = 0; i < Categories.size(); ++i)
        Categories[i].OnKill();
}
}
