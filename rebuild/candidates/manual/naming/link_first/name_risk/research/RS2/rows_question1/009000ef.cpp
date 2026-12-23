// Leaf: ?AllowPriorityOverlap@CAIStateGroup_WanderAroundShops@@UAE_NXZ
#define FABLE_RETAIL_CAISTATEGROUPBASE
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIStateGroup_WorkBase.h"
class CThingAICreature; class CWorld;
class CAIStateGroup_WanderAroundShops : public CAIStateGroup_WorkBase<CAIStateGroupBase> {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsRunnable();
    virtual bool IsStillValid() const;
    virtual void Update();
    virtual void Cleanup();
    virtual void InitStateGroup(const CWorld &, CThingAICreature &);
    virtual void OnReplace();
    virtual bool InitCreaturePosition();
    virtual bool AllowPriorityOverlap();
private:
};

bool CAIStateGroup_WanderAroundShops::AllowPriorityOverlap()
{
    return true;
}
