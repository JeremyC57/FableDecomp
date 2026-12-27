// NThingShot::CTCShotDefinitionMultiArrow::CTCShotDefinitionMultiArrow(CThing& thing) -- the base's constructor, then the class's own table; no acceleration, not a
//   straight arrow, marked as a multi-arrow shot
// Leaf: ??0CTCShotDefinitionMultiArrow@NThingShot@@QAE@AAVCThing@@@Z
// Retail: Fable.exe 0x007BBC65, 58 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionBase::CTCShotDefinitionBase 0x007BF460.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionMultiArrow.h"
#pragma optimize("s", on)

NThingShot::CTCShotDefinitionMultiArrow::CTCShotDefinitionMultiArrow(CThing& thing)
    : CTCShotDefinitionBase(thing), Acceleration(0.0f, 0.0f, 0.0f), StraightArrow(false)
{
    SetMultiArrowShotType(true);
}
