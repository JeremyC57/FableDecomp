// NThingShot::CTCShotDefinitionForcePushBall::CTCShotDefinitionForcePushBall(CThing& thing) -- the projectile's constructor, then the class's own table; distance to
//   push 0
// Leaf: ??0CTCShotDefinitionForcePushBall@NThingShot@@QAE@AAVCThing@@@Z
// Retail: Fable.exe 0x004DCAB9, 32 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionProjectile::CTCShotDefinitionProjectile 0x004DC991.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionForcePushBall.h"
#pragma optimize("s", on)

NThingShot::CTCShotDefinitionForcePushBall::CTCShotDefinitionForcePushBall(CThing& thing)
    : CTCShotDefinitionProjectile(thing), DistanceToPush(0.0f)
{
}
