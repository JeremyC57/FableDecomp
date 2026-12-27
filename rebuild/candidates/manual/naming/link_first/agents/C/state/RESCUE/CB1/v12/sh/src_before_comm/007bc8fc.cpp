// Leaf: ?InitMovement@CTCShotDefinitionTearInGround@NThingShot@@MAEXXZ
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_SETVELOCITY_OUTOFLINE
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#include "engine/NThingShot_CTCShotDefinitionTearInGround.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorldMap.h"
#include "engine/CMainGameComponent.h"
#include "engine/NThingShotHelpers.h"
#pragma optimize("s", on)

template <class T> bool FABLE_FASTCALL IS_THING_ALIVE(const T& thing);   // 0x00436380

void NThingShot::CTCShotDefinitionTearInGround::InitMovement()
{
    if (!IS_THING_ALIVE(GetPTargetThing()))
        return;
    CTCPhysicsBase* physics = ParentThing->GetPhysicsTC();
    C3DVector direction = GetCreatureFireAtPos(*GetPTargetThing()) - physics->GetPosition();
    direction.Z = 0.0f;
    direction.AccurateNormalise();
    C3DVector ground = physics->GetPosition();
    ground.Z = GetWorldMap().GetGroundSizeZAt(ground);
    physics->ResetPosition(direction * 2.0f + ground);
    const float speed = GetShotDef().Speed / CMainGameComponent::GetConstantFPS();
    physics->SetVelocity(direction * speed);
    physics->SetInteractionFlags(0x14);
    ParentThing->AddTC("CTCHitOnCollision", false, 0);
    UpdateMovement();
}
