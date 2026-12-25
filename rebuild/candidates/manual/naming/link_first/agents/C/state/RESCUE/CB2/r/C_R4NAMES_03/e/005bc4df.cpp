// protected: void __thiscall NInventory::CTCInventoryBase::SetCanItemBeUsed(long)
// Leaf: ?SetCanItemBeUsed@CTCInventoryBase@NInventory@@IAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BC4DF.
// Name: as in the PDB name sets; the class is the one of the shared header.
#pragma optimize("s", on)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BC4DF, length 34 bytes.
// Callees: the item-def lookup @ 0x005D9710 (`__fastcall`, the def index in ecx; returns the matching
//          inventory record or 0 -- manifest label "GetInventoryCategory").
// Callers: the CTCInventory highlight refresh @ 0x005819B0 calls 0x005BC505 then 0x005BC4DF with the same index.
// Layout: engine/NInventory_CTCInventoryBase.h (CanItemBeUsed +0x35).
// Pragma: optimize("s", on) -- size TU (one shared epilogue; the speed build duplicates it).
// Shape: a non-positive index stores false directly; otherwise the lookup's non-null test is stored
//        (`test eax,eax ; setne al`).

// NF64 (round 7, q10643): the free stand-in `LookUpInventoryItemDef` is the static __fastcall CTCInventoryItem::GetUseButtonActionType (Ego_r.pdb / FableWin.pdb; the
//   NF59 self row defines it), declared by engine/CTCInventoryItem.h.

#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#include "engine/NInventory_CTCInventoryBase.h"
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_USEBUTTONACTION
#include "engine/CTCInventoryItem.h"

void NInventory::CTCInventoryBase::SetCanItemBeUsed(long defIndex)
{
    if (defIndex > 0)
        CanItemBeUsed = CTCInventoryItem::GetUseButtonActionType(defIndex) != 0;
    else
        CanItemBeUsed = false;
}
