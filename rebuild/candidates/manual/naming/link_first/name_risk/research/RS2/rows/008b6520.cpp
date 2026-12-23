// Leaf: ?Initialise@CCreatureAction_ProjectileCrouch@@UAEXXZ
// Free-function forwarder VC7.1 tail-calls (`jmp rel32`): same signature, no cleanup.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
extern "C" void ForwardTarget_00857520();class CCreatureAction_ProjectileCrouch : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual void FrameUpdate();
private:
};

void CCreatureAction_ProjectileCrouch::Initialise()
{ ForwardTarget_00857520(); }
