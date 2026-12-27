// NInventory::CTCInventoryBase::OnKill() -- marks the inventory as dying and passes the kill on to every category (virtual, slot 14 of the vtable 0x01253DBC)
// Leaf: ?OnKill@CTCInventoryBase@NInventory@@UAEXXZ
#pragma optimize("s", on)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BC9C8, length 61 bytes.
// Callees: NInventory::CCategory::OnKill() @ 0x005BC754, written in this file as well (its row includes this file).
// Name: Ego_r.pdb and FableWin.pdb (public virtual); the byte store is Dying (+0x88).
// Pragma: optimize("s", on) -- size TU (`push 2Ch ; pop esi` divisor).
// Shape: the category count is computed ONCE and `this` is dropped (ecx reused for the element): VC7.1 knows the
//        callee, defined EARLIER IN THE SAME TU, writes no memory, so Categories cannot change across the calls.
//        With CCategory::OnKill only declared the loop re-reads Categories each iteration and keeps `this`.
// Shape of CCategory::OnKill: VC7.1 keeps an empty loop: the entry test computes size(), the loop-invariant size() is hoisted into
//        the preheader (computed a second time, with `ecx` reused for the divisor) and the body is `inc ; cmp ; jb`.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_NINVENTORY_CITEM_ONKILL
#define FABLE_RETAIL_CCATEGORY_ONKILL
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
