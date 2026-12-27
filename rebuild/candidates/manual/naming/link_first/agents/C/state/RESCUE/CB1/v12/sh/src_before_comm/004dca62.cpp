// Leaf: ??0CTCShotDefinitionNymphFun@NThingShot@@QAE@AAVCThing@@@Z
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionNymphFun.h"
#pragma optimize("s", on)

NThingShot::CTCShotDefinitionNymphFun::CTCShotDefinitionNymphFun(CThing& thing)
    : CTCShotDefinitionProjectile(thing), TrapCreated(false)
{
}
