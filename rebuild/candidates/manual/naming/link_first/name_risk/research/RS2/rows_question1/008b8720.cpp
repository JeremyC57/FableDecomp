// Fable.exe (TLC, VC7.1) @ 0x008B8720
// Leaf: ??_GCCreatureAction_PlayCombatAnimationWithLooking@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CCreatureAction_PlayCombatAnimationWithLooking_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_PlayCombatAnimationWithLooking@@HI@Z).
#define FABLE_RETAIL_CCREATUREACTION_PLAYCOMBATANIMATION
#define FABLE_RETAIL_PLAY_COMBAT_ANIMATION_ENTRY
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CCreatureAction_PlayCombatAnimation.h"
class CCreatureActionBase;
class CCreatureAction_PlayCombatAnimationWithLooking : public CCreatureAction_PlayCombatAnimation {
public:
    CCreatureAction_PlayCombatAnimationWithLooking(CThingCreatureBase & a0, const CAnimationEntry & a1, bool a2) : CCreatureAction_PlayCombatAnimation(a0, a1, a2) { }          // scaffolding for the table
private:
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsPreventingLookTurning() const;
    virtual CCreatureActionBase *Clone() const;
private:
};

 CCreatureAction_PlayCombatAnimationWithLooking* Make_008b8720(CThingCreatureBase & a0, const CAnimationEntry & a1, bool a2) { return new CCreatureAction_PlayCombatAnimationWithLooking(a0, a1, a2); }          // scaffolding: writes the table and with it this function
