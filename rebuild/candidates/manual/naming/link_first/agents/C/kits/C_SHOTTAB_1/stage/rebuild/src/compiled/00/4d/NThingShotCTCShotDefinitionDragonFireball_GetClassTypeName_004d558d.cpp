// NThingShot::CTCShotDefinitionDragonFireball::GetClassTypeName() const -- the name "CTCShotDefinitionDragonFireball"
// Leaf: ?GetClassTypeName@CTCShotDefinitionDragonFireball@NThingShot@@UBE?AVCCharString@@XZ
// Retail: Fable.exe 0x004D558D, 16 bytes. Slot 22 of the class table 0x0123D0CC (CTCShotDefinitionDragonFireball).
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionDragonFireball::StatGetClassTypeName 0x004D5562.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionDragonFireball.h"

#pragma optimize("s", on)
CCharString NThingShot::CTCShotDefinitionDragonFireball::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
