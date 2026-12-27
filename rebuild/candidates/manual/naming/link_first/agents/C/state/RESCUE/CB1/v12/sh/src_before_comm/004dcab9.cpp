// Leaf: ??0CTCShotDefinitionForcePushBall@NThingShot@@QAE@AAVCThing@@@Z
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionForcePushBall.h"
#pragma optimize("s", on)

NThingShot::CTCShotDefinitionForcePushBall::CTCShotDefinitionForcePushBall(CThing& thing)
    : CTCShotDefinitionProjectile(thing), DistanceToPush(0.0f)
{
}
