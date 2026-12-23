// CCreatureAction_ScreamerDrainAttack::Clone() -- Allocate a copy of this creature action.
// Leaf: ?Clone@CCreatureAction_ScreamerDrainAttack@@UBEPAVCCreatureActionBase@@XZ
// Layout: retail CCombatActionBase copy0062f3b0 covers0x114 bytes; fields begin+0x114. Generated headers flatten the vptr and omit the real polymorphic base chain. RTTI proves both base classes; local polymorphic model is required.
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_COPYCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define CCreatureAction_ScreamerDrainAttack CCreatureAction_ScreamerDrainAttack_HeaderLayout
#include "engine/CCreatureAction_ScreamerDrainAttack.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_CastWillDrainLifeSpell.h"
class CCreatureActionBase;
#undef CCreatureAction_ScreamerDrainAttack
class CCreatureAction_ScreamerDrainAttack : public CCreatureAction_CastWillDrainLifeSpell {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual void FinishAction();
    virtual bool IsToFaceTargetAtStart() const;
    virtual bool IsToFaceTarget() const;
    virtual long GetAnimationTransitionInTime() const;

public:
};
CCreatureActionBase* CCreatureAction_ScreamerDrainAttack::Clone() const { return new CCreatureAction_ScreamerDrainAttack(*this); }