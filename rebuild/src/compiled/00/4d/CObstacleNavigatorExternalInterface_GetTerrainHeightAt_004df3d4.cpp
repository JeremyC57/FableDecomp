// CObstacleNavigatorExternalInterface::GetTerrainHeightAt(const C3DVector&) const -- returns 0.0f
// Leaf: ?GetTerrainHeightAt@CObstacleNavigatorExternalInterface@@UBEMABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DF3D4, slot 2 of the class table 0x01241D04.
// Both PDBs have the name (tc_register.obj).
#pragma optimize("s", on)
#include "engine/CObstacleNavigatorExternalInterface.h"

float CObstacleNavigatorExternalInterface::GetTerrainHeightAt(const C3DVector&) const
{
    return 0.0f;
}
