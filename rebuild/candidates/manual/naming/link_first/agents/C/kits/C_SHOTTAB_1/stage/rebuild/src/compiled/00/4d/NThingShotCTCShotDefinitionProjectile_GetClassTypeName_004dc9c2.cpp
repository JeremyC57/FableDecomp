// NThingShot::CTCShotDefinitionProjectile::GetClassTypeName() const -- the name "CTCShotDefinitionProjectile"
// Leaf: ?GetClassTypeName@CTCShotDefinitionProjectile@NThingShot@@UBE?AVCCharString@@XZ
// Retail: Fable.exe 0x004DC9C2, 16 bytes. Slot 22 of the class table 0x01240CCC (CTCShotDefinitionProjectile).
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionProjectile::StatGetClassTypeName 0x004D53A8.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionProjectilePredictive.h"

#pragma optimize("s", on)
CCharString NThingShot::CTCShotDefinitionProjectile::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
