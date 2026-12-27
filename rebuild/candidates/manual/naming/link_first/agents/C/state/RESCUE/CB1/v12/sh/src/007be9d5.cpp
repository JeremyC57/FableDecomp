// NThingShot::CTCShotDefinitionQueenHornetShot::GetClassTypeName() const -- the name "CTCShotDefinitionQueenHornetShot"
// Leaf: ?GetClassTypeName@CTCShotDefinitionQueenHornetShot@NThingShot@@UBE?AVCCharString@@XZ
// Retail: Fable.exe 0x007BE9D5, 23 bytes. Slot 22 of the class table 0x0126DFEC (CTCShotDefinitionQueenHornetShot).
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CCharString::CCharString 0x0099EBF0.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionSpreadShotProjectile.h"

#pragma optimize("s", on)
CCharString NThingShot::CTCShotDefinitionQueenHornetShot::GetClassTypeName() const
{
    return CCharString("CTCShotDefinitionQueenHornetShot", -1);
}
