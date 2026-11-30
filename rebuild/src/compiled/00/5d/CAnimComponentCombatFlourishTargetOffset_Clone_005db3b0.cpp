// CAnimComponentCombatFlourishTargetOffset::Clone() const -- a fresh component from the virtual Alloc (slot 4), then the flag and the offset copied
// Leaf: ?Clone@CAnimComponentCombatFlourishTargetOffset@@UBEPAVCAnimComponentBase@@XZ
// Header port (NF524, 2026-11-30; NF520 SLOT_QUEUE n35, R520-2 port_onto_header): defined on the real class of
//   engine/CAnimComponentCombatFlourishTargetOffset.h (FABLE_RETAIL_ANIMCOMPONENT: TargetOffset +0x08, TargetOffsetVector +0x09, byte-packed;
//   RTTI vtable 0x01255760 slot 5, the Ego_r.pdb / FableWin.pdb spelling), in the preamble of the landed 0x005DB340. Was the same member on a
//   local CAnimComponentBase model (v0..v4 placeholders).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_ANIMCOMPONENT
#include "fable_string.h"
#include "engine/CAnimComponentCombatFlourishTargetOffset.h"

CAnimComponentBase* CAnimComponentCombatFlourishTargetOffset::Clone() const
{
    CAnimComponentCombatFlourishTargetOffset* component = (CAnimComponentCombatFlourishTargetOffset*)Alloc();
    component->TargetOffset = TargetOffset;
    component->TargetOffsetVector = TargetOffsetVector;
    return component;
}
