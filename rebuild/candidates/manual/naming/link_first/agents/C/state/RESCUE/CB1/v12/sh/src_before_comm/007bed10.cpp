// Leaf: ?IsToDie@CTCShotDefinitionBase@NThingShot@@QBE_NXZ
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#define FABLE_RETAIL_CWORLD
#include "engine/CWorld.h"
#include "engine/NThingShot_CTCShotDefinitionBase.h"

bool NThingShot::CTCShotDefinitionBase::IsToDie() const
{
    return DieOnFrame > 0 && CWorld::GetFrame() > DieOnFrame;
}
