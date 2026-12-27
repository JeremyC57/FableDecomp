// Leaf: ??0CTCShotDefinitionBase@NThingShot@@QAE@AAVCThing@@@Z
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionBase.h"
#include "engine/CThing.h"

NThingShot::CTCShotDefinitionBase::CTCShotDefinitionBase(CThing& thing)
    : CTCBase(thing), SubShotsTriggered(false), MadeSound(false), CanBeDeflected(true), InitialVelocity(-1.0f),
      PBestCollisionThing(0), BestCollisionType(COLLIDE_TYPE_NONE), PBestCollisionHitLocation(0), MultiArrowShotType(false)
{
}
