// CTCInventoryExperience::ProcessButtonBReleased() -- B on the experience screen: from the item list, the pending spend action is assigned
//   first (ProcessExperienceActionAssign), then the base inventory's B handling (qualified NInventory::CTCInventoryBase call, tail jump)
// Leaf: ?ProcessButtonBReleased@CTCInventoryExperience@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00576C39, 22 bytes. Slot 59 of CTCInventoryExperience's primary vtable 0x0124F11C.
// Shape: `push esi ; mov esi,ecx ; cmp dword [esi+1Ch],1 ; jne ; call 0x00576C0B ; mov ecx,esi ; pop esi ; jmp 0x005BC66F`.
// Port (agent DEF39, 2026-12-07, F38-2): onto engine/CTCInventoryExperience.h (add-only FABLE_RETAIL_CTCINVENTORYEXPERIENCE_PROCESSBUTTONBRELEASED
//   declares the override; _SPENDACTIONS declares ProcessExperienceActionAssign) and engine/NInventory_CTCInventoryBase.h (_VTABLE: the
//   base slot 59 and InventorySelectionState +0x1C). Was the extern "C" __fastcall stand-in @ProcessButtonBReleased@4 over a row-local
//   struct, binding the made-up @Helper_00576c0b@4 / @Tail_005bc66f@4. Names: Ego_r.pdb + FableWin.pdb
//   ?ProcessButtonBReleased@CTCInventoryExperience@@UAEXXZ, ?ProcessExperienceActionAssign@CTCInventoryExperience@@QAEXXZ,
//   ?ProcessButtonBReleased@CTCInventoryBase@NInventory@@UAEXXZ.
// Size mode: 0x00576C39 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDACTIONS
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_PROCESSBUTTONBRELEASED
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventoryExperience.h"

void CTCInventoryExperience::ProcessButtonBReleased()
{
    if (InventorySelectionState == INVENTORY_SELECTION_STATE_ITEMS)
        ProcessExperienceActionAssign();
    NInventory::CTCInventoryBase::ProcessButtonBReleased();
}
