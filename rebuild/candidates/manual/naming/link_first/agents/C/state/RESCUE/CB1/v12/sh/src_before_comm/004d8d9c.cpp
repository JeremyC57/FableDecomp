// Leaf: ?Alloc@CTCShotDefinitionThrow@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionThrowPredictive.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL NThingShot::CTCShotDefinitionThrow::Alloc(CThing& thing)
{
    return new CTCShotDefinitionThrow(thing);
}
