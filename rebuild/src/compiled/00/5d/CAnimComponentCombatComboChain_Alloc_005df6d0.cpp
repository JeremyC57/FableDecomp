// CAnimComponentCombatComboChain::Alloc() const -- virtual factory: a new default CAnimComponentCombatComboChain (reference count 1)
// Leaf: ?Alloc@CAnimComponentCombatComboChain@@UBEPAVCAnimComponentBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005DF6D0, 31 bytes, thiscall (this unused); slot 4 of the class table 0x012556E8.
// Name: Ego_r.pdb and FableWin.pdb. The row was a free function with a made-up name.
// Callee: operator new @ 0x00BFEA1A (16 bytes); the constructor 0x005DF6B0, a body in the class, is expanded in place.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_CANIMCOMPONENTCOMBATCOMBOCHAIN_CTOR_BODY
#include "fable_string.h"
#include "engine/CAnimComponentCombatComboChain.h"

CAnimComponentBase* CAnimComponentCombatComboChain::Alloc() const
{
    return new CAnimComponentCombatComboChain;
}
