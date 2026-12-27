// NThingShot::CTCShotDefinitionForcePushBall::GetClassTypeName() const -- the name "CTCShotDefinitionForcePushBall"
// Leaf: ?GetClassTypeName@CTCShotDefinitionForcePushBall@NThingShot@@UBE?AVCCharString@@XZ
// Retail: Fable.exe 0x004DCAD9, 16 bytes. Slot 22 of the class table 0x01240FAC (CTCShotDefinitionForcePushBall).
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionForcePushBall::StatGetClassTypeName 0x004D5529.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionForcePushBall.h"

#pragma optimize("s", on)
CCharString NThingShot::CTCShotDefinitionForcePushBall::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
