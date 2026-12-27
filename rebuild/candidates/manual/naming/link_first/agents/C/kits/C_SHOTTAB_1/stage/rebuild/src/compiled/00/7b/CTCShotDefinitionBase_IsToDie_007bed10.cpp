// NThingShot::CTCShotDefinitionBase::IsToDie() const -- true once the frame at which the shot is to end is past
// Leaf: ?IsToDie@CTCShotDefinitionBase@NThingShot@@QBE_NXZ
// Retail: Fable.exe 0x007BED10, 31 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CWorld::GetFrame 0x0049D870.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#define FABLE_RETAIL_CWORLD
#include "engine/CWorld.h"
#include "engine/NThingShot_CTCShotDefinitionBase.h"

bool NThingShot::CTCShotDefinitionBase::IsToDie() const
{
    return DieOnFrame > 0 && CWorld::GetFrame() > DieOnFrame;
}
