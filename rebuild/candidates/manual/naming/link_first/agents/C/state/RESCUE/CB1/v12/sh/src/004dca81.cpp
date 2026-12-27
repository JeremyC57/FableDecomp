// NThingShot::CTCShotDefinitionNymphFun::GetClassTypeName() const -- the name "CTCShotDefinitionNymphFun"
// Leaf: ?GetClassTypeName@CTCShotDefinitionNymphFun@NThingShot@@UBE?AVCCharString@@XZ
// Retail: Fable.exe 0x004DCA81, 16 bytes. Slot 22 of the class table 0x01240E3C (CTCShotDefinitionNymphFun).
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionNymphFun::StatGetClassTypeName 0x004D5401.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionNymphFun.h"

#pragma optimize("s", on)
CCharString NThingShot::CTCShotDefinitionNymphFun::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
