// Leaf: ??0CTCShotDefinitionMultiArrow@NThingShot@@QAE@AAVCThing@@@Z
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionMultiArrow.h"
#pragma optimize("s", on)

NThingShot::CTCShotDefinitionMultiArrow::CTCShotDefinitionMultiArrow(CThing& thing)
    : CTCShotDefinitionBase(thing), Acceleration(0.0f, 0.0f, 0.0f), StraightArrow(false)
{
    SetMultiArrowShotType(true);
}
