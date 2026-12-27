// NThingShot::CTCShotDefinitionProjectile::UpdateMovement() -- turns gravity on once the target is passed
// Leaf: ?UpdateMovement@CTCShotDefinitionProjectile@NThingShot@@MAEXXZ
// Retail: Fable.exe 0x007BBC47, 30 bytes. Slot 35 of 6 of the 14 class tables of the shot definitions.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionBase::HasPassedTarget 0x007BF3D0.
// Slot 38 of the thing's physics component is CTCPhysicsBase::EnableGravity(bool).
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCPHYSICSBASE
#include "engine/NThingShot_CTCShotDefinitionProjectilePredictive.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#pragma optimize("s", on)

void NThingShot::CTCShotDefinitionProjectile::UpdateMovement()
{
    if (HasPassedTarget())
        ParentThing->GetPhysicsTC()->EnableGravity(true);
}
