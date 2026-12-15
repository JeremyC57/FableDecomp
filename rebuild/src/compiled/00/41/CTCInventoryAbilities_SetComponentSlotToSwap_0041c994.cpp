// CTCInventoryAbilities::SetComponentSlotToSwap(NUISystem::CComponent*) -- stores the argument at this+0x13c
// Leaf: ?SetComponentSlotToSwap@CTCInventoryAbilities@@QAEXPAVCComponent@NUISystem@@@Z
// Retail: Fable.exe @ 0x0041C994, 13 bytes (`mov eax,[esp+4] ; mov [ecx+0x13c],eax ; ret 4`). Ego_r.pdb release\ui_manager.obj proc
// 53 (CTCInventoryAbilities::SetComponentSlotToSwap, 13 bytes) and FableWin.pdb public ?SetComponentSlotToSwap@CTCInventoryAbilities@@QAEXPAVCComponent@NUISystem@@@Z; the landed callers bind this name at this address
// (reloc_bindings). Respelt (PLAN3 N1 kit N1_INV1) from the stand-in ?CObservable_AddExclusiveObserver@@YIXPAUCObservable@@PAX1@Z, a name the tree had given to
// several different setters (retail does not fold identical bodies: each setter keeps its own address). The body is the
// header's inline one (opt-in SWAPSETTERS), the form the caller 0x0041E6D3 already emits, so every copy is the same pick-any COMDAT.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_SWAPSETTERS
#include "engine/CTCInventoryAbilities.h"

namespace {   // Fidelity: scaffolding, not retail (emits the inline member's pick-any COMDAT, as its callers' copies; never called; r16's form)
typedef void (CTCInventoryAbilities::*SetComponentSlotToSwapPtr)(NUISystem::CComponent*);
SetComponentSlotToSwapPtr AddressOfSetComponentSlotToSwap() { return &CTCInventoryAbilities::SetComponentSlotToSwap; }
}
