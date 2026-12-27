// NThingShot::CTCShotDefinitionDrainLife::GetClassTypeName() const -- the name "CTCShotDefinitionDrainLife"
// Leaf: ?GetClassTypeName@CTCShotDefinitionDrainLife@NThingShot@@UBE?AVCCharString@@XZ
// Retail: Fable.exe 0x004DB18B, 16 bytes. Slot 22 of the class table 0x012403F4 (CTCShotDefinitionDrainLife).
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: NThingShot::CTCShotDefinitionDrainLife::StatGetClassTypeName 0x004D554F.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionDrainLife.h"

#pragma optimize("s", on)
CCharString NThingShot::CTCShotDefinitionDrainLife::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
