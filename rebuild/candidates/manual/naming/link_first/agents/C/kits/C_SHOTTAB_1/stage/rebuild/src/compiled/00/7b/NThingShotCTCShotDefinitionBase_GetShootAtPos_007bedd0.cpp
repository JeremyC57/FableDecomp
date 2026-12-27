// NThingShot::CTCShotDefinitionBase::GetShootAtPos() const -- the place the shot was aimed at
// Leaf: ?GetShootAtPos@CTCShotDefinitionBase@NThingShot@@IBE?AVC3DVector@@XZ
// Retail: Fable.exe 0x007BEDD0, 24 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionBase.h"

C3DVector NThingShot::CTCShotDefinitionBase::GetShootAtPos() const
{
    return reinterpret_cast<const C3DVector&>(TargetPos);   // stored without alignment, +0x51
}
