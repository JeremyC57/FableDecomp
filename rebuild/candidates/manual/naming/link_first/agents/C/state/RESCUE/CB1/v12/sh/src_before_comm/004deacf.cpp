// Leaf: ?Alloc@CTCShotDefinitionNymphFun@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionNymphFun.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL NThingShot::CTCShotDefinitionNymphFun::Alloc(CThing& thing)
{
    return new CTCShotDefinitionNymphFun(thing);
}
