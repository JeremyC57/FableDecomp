// CObstacleNavigatorExternalInterface::PeekNavigatorMaxSpeed(const C3DVector&) const -- returns 0.0f
// Leaf: ?PeekNavigatorMaxSpeed@CObstacleNavigatorExternalInterface@@UBEMABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DF46E, slot 10 of the class table 0x01241D04.
// Both PDBs have the name (tc_register.obj).
#pragma optimize("s", on)
#include "engine/CObstacleNavigatorExternalInterface.h"

float CObstacleNavigatorExternalInterface::PeekNavigatorMaxSpeed(const C3DVector&) const
{
    return 0.0f;
}
