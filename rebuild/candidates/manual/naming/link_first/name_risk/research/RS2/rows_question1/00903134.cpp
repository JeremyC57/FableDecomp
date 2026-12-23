// Leaf: ?IsCombatStateGroup@CAIStateGroup_HoverHornetQueen@@UBE_NXZ
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroup_HoverMovementBase.h"
class CAIBrain; class CCharString; class CThingAICreature; enum EAIStateGroupType; enum EScriptAIPriority;
class CAIStateGroup_HoverHornetQueen : public CAIStateGroup_HoverMovementBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsCombatStateGroup() const;
    virtual void Initialise(CAIBrain &, CThingAICreature &, long, EScriptAIPriority, const CCharString &);
    virtual bool IsRunnable();
    virtual void Update();
    virtual void OnReplace();
    virtual EAIStateGroupType GetStateGroupType() const;
    virtual bool IsTimingCritical() const;
private:
};

bool CAIStateGroup_HoverHornetQueen::IsCombatStateGroup() const
{
    return false;
}
