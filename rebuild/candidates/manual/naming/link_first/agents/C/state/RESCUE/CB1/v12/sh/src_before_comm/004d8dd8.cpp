// Leaf: ?Alloc@CTCShotDefinitionThrowPredictive@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionThrowPredictive.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL NThingShot::CTCShotDefinitionThrowPredictive::Alloc(CThing& thing)
{
    return new CTCShotDefinitionThrowPredictive(thing);
}
