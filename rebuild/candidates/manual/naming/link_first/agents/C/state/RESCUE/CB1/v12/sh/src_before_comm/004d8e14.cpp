// Leaf: ?Alloc@CTCShotDefinitionTearInGround@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionTearInGround.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL NThingShot::CTCShotDefinitionTearInGround::Alloc(CThing& thing)
{
    return new CTCShotDefinitionTearInGround(thing);
}
