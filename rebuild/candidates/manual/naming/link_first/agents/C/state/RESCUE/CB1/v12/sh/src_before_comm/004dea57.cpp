// Leaf: ?Alloc@CTCShotDefinitionProjectile@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionProjectilePredictive.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL NThingShot::CTCShotDefinitionProjectile::Alloc(CThing& thing)
{
    return new CTCShotDefinitionProjectile(thing);
}
