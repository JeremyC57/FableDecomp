// Leaf: ?UpdateMovement@CTCShotDefinitionTearInGround@NThingShot@@MAEXXZ
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CWORLDMAP
#include "engine/NThingShot_CTCShotDefinitionTearInGround.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorldMap.h"
#pragma optimize("s", on)

void NThingShot::CTCShotDefinitionTearInGround::UpdateMovement()
{
    ParentThing->GetPhysicsTC()->EnableGravity(false);
    C3DVector position = ParentThing->GetPhysicsTC()->GetPosition();
    position.Z = GetWorldMap().GetGroundSizeZAt(position);
    ParentThing->GetPhysicsTC()->SetPosition(position);
}
