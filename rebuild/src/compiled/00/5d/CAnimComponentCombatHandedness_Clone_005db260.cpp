// CAnimComponentCombatHandedness::Clone() const -- a fresh component from the virtual Alloc, then StartHandedness and EndHandedness copied
// Leaf: ?Clone@CAnimComponentCombatHandedness@@UBEPAVCAnimComponentBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005DB260, thiscall; slot 5 of the class table 0x012556C0.
// Name: Ego_r.pdb and FableWin.pdb. The row was a free function with a made-up name.
// Callee: Alloc, slot 4, through the class table.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_ANIMCOMPONENT
#include "fable_string.h"
#include "engine/CAnimComponentCombatHandedness.h"

CAnimComponentBase* CAnimComponentCombatHandedness::Clone() const
{
    CAnimComponentCombatHandedness* component = (CAnimComponentCombatHandedness*)Alloc();
    component->StartHandedness = StartHandedness;
    component->EndHandedness = EndHandedness;
    return component;
}
