// Leaf: ?DrawGetPhysicsDebugInfo@CTCPhysicsBase@@UBE_NAAVCThingPhysicalDebugInfo@@@Z
// Flags: /O2 /Oy /W3
// FableWin 024701F0 and Ego_r 006EC410. Both the editor and retail render callers read this same global.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHINGPHYSICAL_DEBUGDRAW_PASS24
#define FABLE_RETAIL_DISPLAY_PHYSICS_DEBUG
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingPhysicalDebugInfo.h"

bool CTCPhysicsBase::DrawGetPhysicsDebugInfo(CThingPhysicalDebugInfo& info) const
{
    if (GDisplayPhysicsDebug) {
        info.Moving = Moving;
        info.OnGround = IsOnGroundSurface();
        info.OnMesh = IsOnMeshSurface();
        info.Collidable = CanCollideWithThings();
        info.Interactable = CanInteractWithThings();
        info.Immoveable = IsImmoveable();
        return true;
    }
    return false;
}
