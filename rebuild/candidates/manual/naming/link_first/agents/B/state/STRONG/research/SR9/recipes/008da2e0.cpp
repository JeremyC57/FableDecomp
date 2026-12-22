// Leaf: ?OnActivate@CModeScorpionKingExhausted@NCreatureMode@@UAEXXZ
#define FABLE_RETAIL_CTCTARGETED
#define FABLE_RETAIL_CTHINGPHYSICAL_HITSETTERS
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCTargeted.h"
#include "engine/CDefPointer.h"
#include "engine/CScorpionKingBattleDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"

namespace NCreatureMode {
class CModeScorpionKingExhausted : public CModeStandBase {
public:
    virtual void OnActivate();
private:
    long                RecoveryCount;               // +0x68
    CAnimFilterOfGroup  Filter;                      // +0x6c
    CThingCreatureBase* PCreature;                   // +0x78
    bool                bRecovering;                 // +0x7c
};

void CModeScorpionKingExhausted::OnActivate()
{
    CModeStandBase::OnActivate();
    CDefPointer<const CScorpionKingBattleDef> def;
    GetParentThing().PeekBaseDef().GetSubDef(&def);
    float exhausted_time = def->UnderGroundTime;
    CTCTargeted* targeted = 0;
    GetParentThing().GetTC(TCI_TARGETED, &targeted);
    targeted->SetTargetable(false);
    RecoveryCount = (long)(exhausted_time * CMainGameComponent::GetConstantFPS());
    CModeBase::OnActivate();
    GetParentThing().GetPhysicsTC()->SetInteractionFlags(8);
    CThingCreatureBase& creature = static_cast<CThingCreatureBase&>(GetParentThing());
    creature.SetAsDamageable(false);
    if (!creature.IsPerformingAnyAction())
        PCreature->SetAsDrawable(false);
}
}
