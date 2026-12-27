// NThingShot::CTCShotDefinitionBase::HasPassedTarget() const -- true when the last step of the shot leads away from the target
// Leaf: ?HasPassedTarget@CTCShotDefinitionBase@NThingShot@@IBE_NXZ
// Retail: Fable.exe 0x007BF3D0, 139 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// TargetPos lies unaligned at +0x51, hence the cast.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_LASTPOSITION
#define FABLE_RETAIL_CTCPHYSICSBASE_STATTYPE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/NThingShot_CTCShotDefinitionBase.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"

bool NThingShot::CTCShotDefinitionBase::HasPassedTarget() const
{
    const CTCPhysicsBase* physics;
    ParentThing->PeekTC(&physics);
    C3DVector moved = physics->GetPosition() - physics->GetLastPosition();
    C3DVector to_target = reinterpret_cast<const C3DVector&>(TargetPos) - physics->GetPosition();
    if (to_target.Dot(moved) < 0.0f)
        return true;
    return false;
}
