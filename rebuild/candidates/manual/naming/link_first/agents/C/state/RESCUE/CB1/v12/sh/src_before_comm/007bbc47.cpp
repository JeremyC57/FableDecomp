// Leaf: ?UpdateMovement@CTCShotDefinitionProjectile@NThingShot@@MAEXXZ
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCPHYSICSBASE
#include "engine/NThingShot_CTCShotDefinitionProjectilePredictive.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#pragma optimize("s", on)

void NThingShot::CTCShotDefinitionProjectile::UpdateMovement()
{
    if (HasPassedTarget())
        ParentThing->GetPhysicsTC()->EnableGravity(true);
}
