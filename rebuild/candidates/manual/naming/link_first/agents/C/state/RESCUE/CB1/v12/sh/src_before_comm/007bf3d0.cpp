// Leaf: ?HasPassedTarget@CTCShotDefinitionBase@NThingShot@@IBE_NXZ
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
