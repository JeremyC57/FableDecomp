// NInventory::CTCInventoryBase::ProcessButtonBReleased() -- B on the inventory: from the category list, close (AddCloseInventoryEvent);
//   from the item list, back to the categories (SetInventorySelectionState(INVENTORY_SELECTION_STATE_CATEGORIES))
// Leaf: ?ProcessButtonBReleased@CTCInventoryBase@NInventory@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BC66F, 30 bytes; size TU. Slot 59 of NInventory::CTCInventoryBase's vtable 0x01253DBC.
// Shape: `switch` on InventorySelectionState (+0x1C): `sub eax,0 ; je` -> tail `jmp [eax+80h]` (slot 32 AddCloseInventoryEvent);
//   `dec eax ; jne ret` -> `push 0 ; call [eax+0B8h]` (slot 46 SetInventorySelectionState).
// Port (agent DEF38, 2026-12-07, R37-1): onto engine/NInventory_CTCInventoryBase.h (FABLE_RETAIL_CTCINVENTORYBASE_VTABLE declares both
//   called slots and slot 59 itself); was the free __fastcall stand-in ?CTCInventoryBase_ProcessButtonBReleased@@YIXPAUCTCInventoryBase@@@Z
//   over a row-local struct. Name: Ego_r.pdb + FableWin.pdb ?ProcessButtonBReleased@CTCInventoryBase@NInventory@@UAEXXZ.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#include "engine/NInventory_CTCInventoryBase.h"

#pragma optimize("s", on)
void NInventory::CTCInventoryBase::ProcessButtonBReleased()
{
    switch (InventorySelectionState) {
    case INVENTORY_SELECTION_STATE_CATEGORIES: AddCloseInventoryEvent(); break;
    case INVENTORY_SELECTION_STATE_ITEMS: SetInventorySelectionState(INVENTORY_SELECTION_STATE_CATEGORIES); break;
    }
}
