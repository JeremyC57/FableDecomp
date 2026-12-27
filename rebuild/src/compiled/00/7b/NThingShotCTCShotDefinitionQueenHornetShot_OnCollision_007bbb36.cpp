// NThingShot::CTCShotDefinitionQueenHornetShot::OnCollision(ECollideType type, const C3DVector& position, const C3DVector& normal, CThing* thing) -- the base's version
// Leaf: ?OnCollision@CTCShotDefinitionQueenHornetShot@NThingShot@@UAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z
// Retail: Fable.exe 0x007BBB36, 5 bytes. Slot 28 of the class table 0x0126DFEC (CTCShotDefinitionQueenHornetShot).
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionBase::OnCollision 0x007BF510.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionSpreadShotProjectile.h"

#pragma optimize("s", on)
void NThingShot::CTCShotDefinitionQueenHornetShot::OnCollision(ECollideType type, const C3DVector& position, const C3DVector& normal, CThing* thing)
{
    CTCShotDefinitionBase::OnCollision(type, position, normal, thing);
}
