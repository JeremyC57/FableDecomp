// NThingShot::CTCShotDefinitionTearInGround::OnPassingTarget() -- the shot ends two seconds after it has passed the target
// Leaf: ?OnPassingTarget@CTCShotDefinitionTearInGround@NThingShot@@MAEXXZ
// Retail: Fable.exe 0x007BBE24, 16 bytes. Slot 41 of the class table 0x0123CF9C (CTCShotDefinitionTearInGround).
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionBase::SetDieInSeconds 0x007BED90.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionTearInGround.h"

#pragma optimize("s", on)
void NThingShot::CTCShotDefinitionTearInGround::OnPassingTarget()
{
    SetDieInSeconds(2.0f);
}
