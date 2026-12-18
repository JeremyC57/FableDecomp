// CThing::GetThingStandingOn() const -- the base thing stands on nothing: returns null (const overload; slot 39, after the non-const slot 38 as VC7.1 orders overloads)
// Leaf: ?GetThingStandingOn@CThing@@UBEPBV1@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004CD250, 3 bytes, thiscall: `xor eax,eax ; ret`. New manifest row (missing-code inventory, kit MC1_CTHING_1):
//   a vftable slot with no manifest line; the full-link probe found the leaf unresolved (2026-12-18, class (b) code).
// Identity: slot 39 of CThing's own RTTI vftable 0x01239ABC (rebuild/manifest/rtti-vtables.tsv) holds 0x004CD250; the slot order is
//   engine/CThing.h's declaration order (the landed siblings DrawIsInDrawList 0x004CD1E0 slot 30, DrawGetThingDisplayInformation
//   0x004CD220 slot 34, DrawGetPhysicsDebugInfo 0x004CD230 slot 35); the spelling is a FableWin.pdb public (one PDB set: Ego_r.pdb and Ego_d have no line for it) and the one
//   reloc_bindings.tsv binds to this address for the landed callers.
// Shape: the landed siblings' text (same opt-ins, engine/CThing.h).
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CThing.h"
const CThing* CThing::GetThingStandingOn() const
{
    return 0;
}
