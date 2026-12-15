// CTCInventory::SetThingToAssign(long) -- stores the argument at this+0x134
// Leaf: ?SetThingToAssign@CTCInventory@@QAEXJ@Z
// Retail: Fable.exe @ 0x0041CA31, 13 bytes (`mov eax,[esp+4] ; mov [ecx+0x134],eax ; ret 4`). Ego_r.pdb release\ui_manager.obj proc
// 54 (CTCInventory::SetThingToAssign, 13 bytes) and FableWin.pdb public ?SetThingToAssign@CTCInventory@@QAEXJ@Z; the landed callers bind this name at this address
// (reloc_bindings). Respelt (PLAN3 N1 kit N1_INV1) from the stand-in ?CObservable_AddExclusiveObserver@@YIXPAUCObservable@@PAX1@Z, a name the tree had given to
// several different setters (retail does not fold identical bodies: each setter keeps its own address). The body is the
// header's inline one (opt-in SWAPSETTERS), the form the caller 0x0041E6D3 already emits, so every copy is the same pick-any COMDAT.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CTCINVENTORY_SWAPSETTERS
#include "engine/CTCInventory.h"

namespace {   // Fidelity: scaffolding, not retail (emits the inline member's pick-any COMDAT, as its callers' copies; never called; r16's form)
typedef void (CTCInventory::*SetThingToAssignPtr)(long);
SetThingToAssignPtr AddressOfSetThingToAssign() { return &CTCInventory::SetThingToAssign; }
}
