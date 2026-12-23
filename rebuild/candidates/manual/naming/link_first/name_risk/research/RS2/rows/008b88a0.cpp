// Leaf: ?Clone@CCreatureAction_PlayCombatAnimationWithLooking@@UBEPAVCCreatureActionBase@@XZ
// CCreatureAction_PlayCombatAnimationWithLooking::Clone() -- new CCreatureAction_PlayCombatAnimationWithLooking(*this) with the implicit copy constructors inlined
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B88A0, length 89 bytes.
// Callees: operator new @ 0x00BFEA1A (0x118 bytes, null-checked), CCombatActionBase::CCombatActionBase(const CCombatActionBase&) @ 0x0062F3B0.
// Shape: the base CCreatureAction_PlayCombatAnimation's implicit copy constructor is inlined (base copy out of line, its vtable 0x0127A604,
// the three flag bytes at +0x114..+0x116 copied one register each), then this class's vtable 0x0127A74C replaces it. sizeof = 0x118: no own data.


#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_COPYCTOR
#define FABLE_RETAIL_CCREATUREACTION_PLAYCOMBATANIMATION
#define FABLE_RETAIL_PLAY_COMBAT_ANIMATION_ENTRY
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CCreatureAction_PlayCombatAnimation.h"
class CCreatureActionBase;
class CCreatureAction_PlayCombatAnimationWithLooking : public CCreatureAction_PlayCombatAnimation {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsPreventingLookTurning() const;
    virtual CCreatureActionBase *Clone() const;
 public:   // vtable 0x0127A74C; adds no data
    
};
CCreatureActionBase * CCreatureAction_PlayCombatAnimationWithLooking::Clone() const
{
    return new CCreatureAction_PlayCombatAnimationWithLooking(*this);
}
