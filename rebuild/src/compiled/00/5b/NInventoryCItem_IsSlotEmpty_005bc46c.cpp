// NInventory::CItem::IsSlotEmpty() const -- true when the slot holds no items (NumberOfItems == 0)
// Leaf: ?IsSlotEmpty@CItem@NInventory@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BC46C, 9 bytes: `xor eax,eax ; cmp [ecx+4],eax ; sete al ; ret`.
// Identity: Ego_r.pdb + FableWin.pdb ?IsSlotEmpty@CItem@NInventory@@QBE_NXZ; engine/NInventory_CTCInventoryBase.h defines it inline
//   (FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22: NumberOfItems +4). Retail's out-of-line copy exists because callers take its
//   address (stlport/fable_algorithm.h: the mem_fun_ref functor `push 5BC46Ch`, 0x005BD974).
// Shape: the header's inline body; TakeIsSlotEmpty below takes the member's address (as those callers do), which makes VC7.1 emit this
//   COMDAT -- it is not part of the retail body (the precedent: the landed ??_G row 0x005C1537's DeleteOne).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#include "fable_compiler.h"
#include "engine/CTCInventoryItem.h"
#include "stlport/fable_containers.h"
#pragma optimize("s",on)
// (size-optimised module, as the inventory rows 0x005C1537 / 0x005C18E3: retail has /Os's `xor eax,eax ; cmp [ecx+4],eax ; sete al`. The
//  pragma sits after the STLport include, which ends its own size blocks with `#pragma optimize("", on)`, and before the header that
//  defines the inline IsSlotEmpty: VC7.1 compiles an inline body with the optimisation state at its definition)
#include "engine/NInventory_CTCInventoryBase.h"

typedef bool (NInventory::CItem::*CItemPredicate)() const;
CItemPredicate TakeIsSlotEmpty()          // forces the COMDAT into the object; not part of the retail body
{
    return &NInventory::CItem::IsSlotEmpty;
}