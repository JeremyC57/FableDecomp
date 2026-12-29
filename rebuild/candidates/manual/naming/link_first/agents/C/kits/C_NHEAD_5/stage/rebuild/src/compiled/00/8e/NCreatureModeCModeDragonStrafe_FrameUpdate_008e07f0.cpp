// NCreatureMode::CModeDragonStrafe::FrameUpdate() -- base update; at the end of the strafe timer set the "strafe out of" action, otherwise move the dragon one frame's worth of Speed along its physics facing
// Leaf: ?FrameUpdate@CModeDragonStrafe@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E07F0, 193 bytes (+ int3 padding), `ret`; vtable 0x012686C8 slot 3.
// Name: FableWin.pdb ?FrameUpdate@CModeDragonStrafe@NCreatureMode@@UAEXXZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTION_DRAGONSTRAFEOUTOF_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_DRAGONSTRAFEOUTOF_CONSTRUCTORS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CMainGameComponent.h"
#include "engine/NCreatureMode_CModeDragonFlyingBase.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CCreatureAction_DragonStrafeOutOf.h"

namespace NCreatureMode {
// No shared header has this class. Members: Ego_r.pdb at the retail offsets (constructor 0x008DDFB0).
class CModeDragonStrafe : public CModeDragonFlyingBase {
public:
    virtual void FrameUpdate();                   // slot 3, 0x008E07F0
private:
    CAnimFilterOfGroup Filter;                    // +0x38
    long Timer;                                   // +0x44
    long BurninateStartTime;                      // +0x48
    long BurninateDuration;                       // +0x4c
    bool Burninated;                              // +0x50
    float Speed;                                  // +0x54
};
}

void NCreatureMode::CModeDragonStrafe::FrameUpdate()
{
    CModeBase::FrameUpdate();
    CThingCreatureBase& creature = static_cast<CThingCreatureBase&>(ParentThing);
    if (--Timer <= 0) {
        creature.SetCurrentAction(CCreatureAction_DragonStrafeOutOf(creature));
        return;
    }
    float step = Speed / CMainGameComponent::GetConstantFPS();
    C3DVector offset = creature.GetPhysicsTC()->GetFacingVector() * step;
    C3DVector position = ParentThing.GetPos() + offset;
    ParentThing.GetPhysicsTC()->SetPosition(position);
}
