// NThingShot::CTCShotDefinitionSpreadShotProjectile::GetClassTypeName() const -- the name "CTCShotDefinitionSpreadShotProjectile"
// Leaf: ?GetClassTypeName@CTCShotDefinitionSpreadShotProjectile@NThingShot@@UBE?AVCCharString@@XZ
// Retail: Fable.exe 0x004DCA52, 16 bytes. Slot 22 of the class table 0x01240D84 (CTCShotDefinitionSpreadShotProjectile).
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionSpreadShotProjectile::StatGetClassTypeName 0x004D53EE.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionSpreadShotProjectile.h"

#pragma optimize("s", on)
CCharString NThingShot::CTCShotDefinitionSpreadShotProjectile::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
