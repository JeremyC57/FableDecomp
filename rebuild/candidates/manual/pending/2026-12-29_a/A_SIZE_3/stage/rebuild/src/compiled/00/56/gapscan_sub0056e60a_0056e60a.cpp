// CTCInventoryExperience::ProcessButtonBHeld() -- the experience screen's override: forwards to NInventory::CTCInventoryBase::ProcessButtonBHeld (0x005BC66E), compiled as a tail call
// Leaf: ?ProcessButtonBHeld@CTCInventoryExperience@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0056E60A, 5 bytes (`jmp rel32` to 0x005BC66E). Virtual slot 55 of the CTCInventoryExperience vtable 0x0124F11C; the base body
//   0x005BC66E is slot 55 of the CTCInventoryBase vtables (rebuild/include/engine/NInventory_CTCInventoryBase.h slot list).
// Names (PLAN6 producer P3): Ego_r.pdb / FableWin.pdb ?ProcessButtonBHeld@CTCInventoryExperience@@UAEXXZ; the callee binds the base member's PDB spelling. Was the free extern "C" `Forward`
//   forwarder to the placeholder ForwardTarget_005bc66e.
// Size mode: 0x0056E60A is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_HELDFORWARDS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventoryExperience.h"

void CTCInventoryExperience::ProcessButtonBHeld()
{
    NInventory::CTCInventoryBase::ProcessButtonBHeld();
}
