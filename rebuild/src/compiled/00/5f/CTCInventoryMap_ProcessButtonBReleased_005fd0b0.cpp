// CTCInventoryMap::ProcessButtonBReleased() -- B on the map screen: from the category list with the world map not yet active, the first
//   release sets WorldMapActive, clears the map screen's primitives (ResetPrimitiveHandles) and switches the selection state
//   (SetInventorySelectionState(INVENTORY_SELECTION_STATE_ITEMS), slot 46); otherwise the base inventory handles it
// Leaf: ?ProcessButtonBReleased@CTCInventoryMap@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005FD0B0, 54 bytes (+10 int3). Slot 59 of CTCInventoryMap's primary vtable 0x01257A9C
//   (0x01257B88).
// Shape: `cmp [esi+1Ch],0 ; jne base ; cmp byte [esi+234h],0 ; jne base ; mov byte [esi+234h],1 ; call ; push 1 ; call [eax+0B8h] ;
//   ret ; base: mov ecx,esi ; jmp` -- an `&&` guard with an early `return`, the qualified base call as the tail.
// Port (agent DEF39, 2026-12-07, F38-2): onto engine/CTCInventoryMap.h (WorldMapActive, Ego_r.pdb, retail +0x234; _CLOSEINVENTORY
//   declares ResetPrimitiveHandles; add-only FABLE_RETAIL_CTCINVENTORYMAP_PROCESSBUTTONBRELEASED declares the override) and
//   engine/NInventory_CTCInventoryBase.h (_VTABLE: InventorySelectionState +0x1C, slot 46 SetInventorySelectionState, slot 59). Was a
//   row-local CTCInventoryBase_Retail model whose tail bound the stand-in ?ProcessButtonBReleased@CTCInventoryBase_Retail@@QAEXXZ to
//   0x005BC66F (now the Ego_r.pdb + FableWin.pdb ?ProcessButtonBReleased@CTCInventoryBase@NInventory@@UAEXXZ); the row-local
//   `m_closing` latch is the PDB WorldMapActive.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYMAP_CLOSEINVENTORY
#define FABLE_RETAIL_CTCINVENTORYMAP_PROCESSBUTTONBRELEASED
#include "engine/CTCInventoryMap.h"

void CTCInventoryMap::ProcessButtonBReleased()
{
    if (InventorySelectionState == INVENTORY_SELECTION_STATE_CATEGORIES && !WorldMapActive) {
        WorldMapActive = true;
        ResetPrimitiveHandles();
        SetInventorySelectionState(INVENTORY_SELECTION_STATE_ITEMS);
        return;
    }
    NInventory::CTCInventoryBase::ProcessButtonBReleased();
}
