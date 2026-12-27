// Leaf: ?Update@CTCShotDefinitionBase@NThingShot@@QAEXXZ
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
