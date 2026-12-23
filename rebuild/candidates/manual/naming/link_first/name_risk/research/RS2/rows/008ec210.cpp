// Leaf: ?FinishAction@CCreatureAction_UndeadIdleUnderground@@UAEXXZ
// Free-function forwarder VC7.1 tail-calls (`jmp rel32`): same signature, no cleanup.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
extern "C" void ForwardTarget();class CCreatureAction_UndeadIdleUnderground : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual void FinishAction();
    virtual bool IsToEvadeAllHits() const;
    virtual long GetAnimationTransitionInTime() const;
private:
};

void CCreatureAction_UndeadIdleUnderground::FinishAction()
{ ForwardTarget(); }
