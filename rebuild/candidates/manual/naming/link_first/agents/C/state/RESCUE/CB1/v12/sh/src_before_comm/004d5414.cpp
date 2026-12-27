// Leaf: ?Alloc@CTCShotDefinitionQueenHornetShot@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionSpreadShotProjectile.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL NThingShot::CTCShotDefinitionQueenHornetShot::Alloc(CThing& thing)
{
    return new CTCShotDefinitionQueenHornetShot(thing);
}
