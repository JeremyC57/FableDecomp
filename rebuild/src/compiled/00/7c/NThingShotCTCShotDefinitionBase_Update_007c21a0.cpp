// NThingShot::CTCShotDefinitionBase::Update() -- one frame of the shot: passing the target, movement, direction, collision; if the shot goes on, sub-shots after
//   their time, effects and the creature's awareness
// Leaf: ?Update@CTCShotDefinitionBase@NThingShot@@QAEXXZ
// Retail: Fable.exe 0x007C21A0, 333 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionBase::HasPassedTarget 0x007BF3D0, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10,
//   CBaseIntelligentPointer::SetPItem 0x00A01B90, CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10, NThingShot::CTCShotDefinitionBase::OnCollisionProper
//   0x007C1000, CTCBase::GetWorld 0x00686A70, CWorld::GetFrame 0x0049D870, CThing::Kill 0x004C9B80, CTCPhysicsBase::SetAsMoving 0x006B0130.
// Empty pointers are taken out of the list of things hit; std::remove is expanded, std::remove_copy 0x00737AD0 is called.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_SETASMOVING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_REMOVE
#define FABLE_RETAIL_STLP_REMOVE_COPY_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#include "engine/NThingShot_CTCShotDefinitionBase.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "stlport/fable_algorithm.h"

void NThingShot::CTCShotDefinitionBase::Update()
{
    if (!PassedTarget && HasPassedTarget()) {
        OnPassingTarget();
        PassedTarget = true;
    }
    UpdateMovement();
    UpdateFacingDirection();
    HitThingsList.erase(std::remove(HitThingsList.begin(), HitThingsList.end(), CIntelligentPointer<const CThing>(0)), HitThingsList.end());
    {
        bool killed_me;
        UpdateCollision(killed_me);
        OnCollisionProper(killed_me);
        if (killed_me)
            return;
    }
    long frame = GetWorld().GetFrame();
    if (PShotDef->NumSubShots > 0 && !SubShotsTriggered
        && (float)(frame - StartFrame) / CMainGameComponent::GetConstantFPS() >= PShotDef->SubShotCreationTime) {
        OnSubShotTrigger();
        SubShotsTriggered = true;
        if (PShotDef->RemoveMainShotOnSubShotCreation)
            ParentThing->Kill(true);
    }
    UpdateEffects();
    UpdateCreatureAwarenessOfMe();
    ParentThing->GetPhysicsTC()->SetAsMoving(true);
}
