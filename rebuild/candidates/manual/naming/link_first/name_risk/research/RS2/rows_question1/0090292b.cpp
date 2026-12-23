// Leaf: ?IsCombatStateGroup@CAIStateGroup_HoverWanderAroundThing@@UBE_NXZ
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroup_HoverMovementBase.h"
class CAIStateGroup_HoverWanderAroundThing : public CAIStateGroup_HoverMovementBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsCombatStateGroup() const;
    virtual bool IsRunnable();
    virtual void Update();
private:
};

bool CAIStateGroup_HoverWanderAroundThing::IsCombatStateGroup() const
{
    return false;
}
