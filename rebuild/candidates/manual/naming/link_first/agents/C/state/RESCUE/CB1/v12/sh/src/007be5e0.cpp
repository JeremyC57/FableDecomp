// NThingShot::CTCShotDefinitionMultiArrow::GetClassTypeName() const -- the name "CTCShotDefinitionMultiArrow"
// Leaf: ?GetClassTypeName@CTCShotDefinitionMultiArrow@NThingShot@@UBE?AVCCharString@@XZ
// Retail: Fable.exe 0x007BE5E0, 23 bytes. Slot 22 of the class table 0x0126DF34 (CTCShotDefinitionMultiArrow).
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CCharString::CCharString 0x0099EBF0.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionMultiArrow.h"

#pragma optimize("s", on)
CCharString NThingShot::CTCShotDefinitionMultiArrow::GetClassTypeName() const
{
    return CCharString("CTCShotDefinitionMultiArrow", -1);
}
