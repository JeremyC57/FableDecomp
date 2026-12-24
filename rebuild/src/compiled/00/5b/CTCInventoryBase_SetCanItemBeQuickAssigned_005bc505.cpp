// Leaf: ?SetCanItemBeQuickAssigned@CTCInventoryBase@NInventory@@IAEXJ@Z
// CTCInventoryBase::SetCanItemBeQuickAssigned(long) -- records whether the highlighted item (by def index) can be quick-assigned: true when the index is positive and the item def lookup finds a record
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BC505, length 34 bytes.
// Callees: the item-def lookup @ 0x005D9710 (`__fastcall`, the def index in ecx; returns the matching
//          inventory record or 0 -- manifest label "GetInventoryCategory").
// Callers: the CTCInventory highlight refresh @ 0x005819B0 calls 0x005BC505 then 0x005BC4DF with the same index.
// Layout: CTCInventoryBase has no engine header; from the Ego_r.pdb layout with the shipped 12-byte vectors
//         (Components +0x0C, Categories +0x20): HighlightedItemNumOwned +0x2C, HighlightedItemMaxOwned +0x30,
//         CanItemBeQuickAssigned +0x34, CanItemBeUsed +0x35.
// Pragma: optimize("s", on) -- size TU (one shared epilogue; the speed build duplicates it).
// Shape: a non-positive index stores false directly; otherwise the lookup's non-null test is stored
//        (`test eax,eax ; setne al`).
#pragma optimize("s", on)
#define FABLE_RETAIL_NINVENTORYCTCINVENTORYBASE_SELFROWS_P4B_R24A
#define FABLE_RETAIL_NINVENTORY_CTCINVENTORYBASE_VSLOTS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
enum EInventoryActionType { EInventoryActionType_Force32 = 0x7fffffff };
#define FABLE_RETAIL_CTCINVENTORYITEM_GETUSEBUTTONACTIONTYPE_DECL
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CTCInventoryItem.h"

void NInventory::CTCInventoryBase::SetCanItemBeQuickAssigned(long defIndex)
{
    if (defIndex > 0)
        CanItemBeQuickAssigned = ((long)CTCInventoryItem::GetUseButtonActionType(defIndex)) != 0;
    else
        CanItemBeQuickAssigned = false;
}
