// CAnimComponentCombatMisc::Clone() const -- a fresh component from the virtual Alloc, then MeleeFlourish and MeleeKnockdown copied
// Leaf: ?Clone@CAnimComponentCombatMisc@@UBEPAVCAnimComponentBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005DB350, thiscall; slot 5 of the class table 0x01255738.
// Name: Ego_r.pdb and FableWin.pdb. The row was a free function with a made-up name.
// Callee: Alloc, slot 4, through the class table.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_ANIMCOMPONENT
#include "fable_string.h"
#include "engine/CAnimComponentCombatMisc.h"

CAnimComponentBase* CAnimComponentCombatMisc::Clone() const
{
    CAnimComponentCombatMisc* component = (CAnimComponentCombatMisc*)Alloc();
    component->MeleeFlourish = MeleeFlourish;
    component->MeleeKnockdown = MeleeKnockdown;
    return component;
}
