// CAnimComponentCombatRecoil::Clone() const -- a fresh component from the virtual Alloc, then RecoilAnimIndex copied
// Leaf: ?Clone@CAnimComponentCombatRecoil@@UBEPAVCAnimComponentBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005DB320, thiscall; slot 5 of the class table 0x01255710.
// Name: Ego_r.pdb and FableWin.pdb. The row was a free function with a made-up name.
// Callee: Alloc, slot 4, through the class table.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_ANIMCOMPONENT
#include "fable_string.h"
#include "engine/CAnimComponentCombatRecoil.h"

CAnimComponentBase* CAnimComponentCombatRecoil::Clone() const
{
    CAnimComponentCombatRecoil* component = (CAnimComponentCombatRecoil*)Alloc();
    component->RecoilAnimIndex = RecoilAnimIndex;
    return component;
}
