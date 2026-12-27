// NThingShot::CTCShotDefinitionProjectilePredictive::GetClassTypeName() const -- the name "CTCShotDefinitionProjectilePredictive"
// Leaf: ?GetClassTypeName@CTCShotDefinitionProjectilePredictive@NThingShot@@UBE?AVCCharString@@XZ
// Retail: Fable.exe 0x004DCAA9, 16 bytes. Slot 22 of the class table 0x01240EF4 (CTCShotDefinitionProjectilePredictive).
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionProjectilePredictive::StatGetClassTypeName 0x004D54DA.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionProjectilePredictive.h"

#pragma optimize("s", on)
CCharString NThingShot::CTCShotDefinitionProjectilePredictive::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
