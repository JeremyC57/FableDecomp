// NThingShot::CTCShotDefinitionThrow::GetClassTypeName() const -- the name "CTCShotDefinitionThrow"
// Leaf: ?GetClassTypeName@CTCShotDefinitionThrow@NThingShot@@UBE?AVCCharString@@XZ
// Retail: Fable.exe 0x004D548A, 16 bytes. Slot 22 of the class table 0x0123CDC4 (CTCShotDefinitionThrow).
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionThrow::StatGetClassTypeName 0x004D5447.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionThrowPredictive.h"

#pragma optimize("s", on)
CCharString NThingShot::CTCShotDefinitionThrow::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
