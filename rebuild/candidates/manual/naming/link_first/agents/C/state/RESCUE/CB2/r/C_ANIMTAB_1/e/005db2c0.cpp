// CAnimComponentCombatComboChain::Clone() const -- a fresh component from the virtual Alloc, then ComboID and ComboStage copied
// Leaf: ?Clone@CAnimComponentCombatComboChain@@UBEPAVCAnimComponentBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005DB2C0, thiscall; slot 5 of the class table 0x012556E8.
// Name: Ego_r.pdb and FableWin.pdb. The row was a free function with a made-up name.
// Callee: Alloc, slot 4, through the class table.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_ANIMCOMPONENT
#include "fable_string.h"
#include "engine/CAnimComponentCombatComboChain.h"

CAnimComponentBase* CAnimComponentCombatComboChain::Clone() const
{
    CAnimComponentCombatComboChain* component = (CAnimComponentCombatComboChain*)Alloc();
    component->ComboID = ComboID;
    component->ComboStage = ComboStage;
    return component;
}
