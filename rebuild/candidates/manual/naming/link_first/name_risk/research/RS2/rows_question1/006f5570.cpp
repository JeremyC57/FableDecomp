// Leaf: ?GetAnimationTransitionInTime@CCreatureAction_ScreamerDrainAttack@@UBEJXZ
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_CastWillDrainLifeSpell.h"
class CCreatureActionBase;
class CCreatureAction_ScreamerDrainAttack : public CCreatureAction_CastWillDrainLifeSpell {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual void FinishAction();
    virtual bool IsToFaceTargetAtStart() const;
    virtual bool IsToFaceTarget() const;
    virtual long GetAnimationTransitionInTime() const;
private:
};

long CCreatureAction_ScreamerDrainAttack::GetAnimationTransitionInTime() const
{
    return 15;
}
