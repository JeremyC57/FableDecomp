// NThingShot::CTCShotDefinitionTearInGround::GetClassTypeName() const -- the name "CTCShotDefinitionTearInGround"
// Leaf: ?GetClassTypeName@CTCShotDefinitionTearInGround@NThingShot@@UBE?AVCCharString@@XZ
// Retail: Fable.exe 0x004D5519, 16 bytes. Slot 22 of the class table 0x0123CF9C (CTCShotDefinitionTearInGround).
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionTearInGround::StatGetClassTypeName 0x004D54ED.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionTearInGround.h"

#pragma optimize("s", on)
CCharString NThingShot::CTCShotDefinitionTearInGround::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
