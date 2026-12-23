// Leaf: ?IsKnockdownStrike@CCreatureAction_UndeadRiseUp@@UBE_NXZ
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureAction_RiseUp.h"
class CCreatureActionBase;
class CCreatureAction_UndeadRiseUp : public CCreatureAction_RiseUp {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual void PerformAction();
    virtual void FinishAction();
    virtual void FrameUpdate();
    virtual void OnAnimationLoaded();
    virtual bool IsKnockdownStrike() const;
    virtual bool IsBlockable() const;
    virtual bool IsToEvadeAllHits() const;
protected:
    virtual bool WaitForMeshToLoad() const;
private:
};

bool CCreatureAction_UndeadRiseUp::IsKnockdownStrike() const
{
    return false;
}
