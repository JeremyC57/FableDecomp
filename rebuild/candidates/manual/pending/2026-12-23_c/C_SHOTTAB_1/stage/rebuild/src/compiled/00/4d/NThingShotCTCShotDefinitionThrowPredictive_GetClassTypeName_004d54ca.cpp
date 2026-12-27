// NThingShot::CTCShotDefinitionThrowPredictive::GetClassTypeName() const -- the name "CTCShotDefinitionThrowPredictive"
// Leaf: ?GetClassTypeName@CTCShotDefinitionThrowPredictive@NThingShot@@UBE?AVCCharString@@XZ
// Retail: Fable.exe 0x004D54CA, 16 bytes. Slot 22 of the class table 0x0123CE9C (CTCShotDefinitionThrowPredictive).
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionThrowPredictive::StatGetClassTypeName 0x004D549F.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionThrowPredictive.h"

#pragma optimize("s", on)
CCharString NThingShot::CTCShotDefinitionThrowPredictive::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
