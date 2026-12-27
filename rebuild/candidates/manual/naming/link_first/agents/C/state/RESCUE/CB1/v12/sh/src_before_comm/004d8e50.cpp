// Leaf: ?Alloc@CTCShotDefinitionDragonFireball@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionDragonFireball.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL NThingShot::CTCShotDefinitionDragonFireball::Alloc(CThing& thing)
{
    return new CTCShotDefinitionDragonFireball(thing);
}
