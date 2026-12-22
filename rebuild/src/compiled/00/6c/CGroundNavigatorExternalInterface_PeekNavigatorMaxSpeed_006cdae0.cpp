// CGroundNavigatorExternalInterface::PeekNavigatorMaxSpeed(const C3DVector& direction) const -- the creature's maximum walking speed
// Leaf: ?PeekNavigatorMaxSpeed@CGroundNavigatorExternalInterface@@UBEMABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CDAE0, 19 bytes, `ret 4`.
// Vtable: CGroundNavigatorExternalInterface 0x0125EC9C (RTTI), slot 10; Ego_r.pdb and FableWin.pdb have the name.
// Callee: CThingCreatureBase's virtual slot 79 (+0x13c), GetMaxWalkingSpeed(const C3DVector&) const.
// Shape: the creature loaded first, the argument through edx.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CGroundNavigatorExternalInterface.h"

float CGroundNavigatorExternalInterface::PeekNavigatorMaxSpeed(const C3DVector& direction) const
{
    float speed = Creature->GetMaxWalkingSpeed(direction);   // the named local keeps the call (a bare return tail-jumps)
    return speed;
}
