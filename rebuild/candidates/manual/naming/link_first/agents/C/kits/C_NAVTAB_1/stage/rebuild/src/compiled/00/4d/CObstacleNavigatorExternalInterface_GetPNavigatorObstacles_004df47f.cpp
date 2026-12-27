// CObstacleNavigatorExternalInterface::GetPNavigatorObstacles() -- none: a null pointer
// Leaf: ?GetPNavigatorObstacles@CObstacleNavigatorExternalInterface@@UAEPAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DF47F, slot 13 of the class table 0x01241D04.
// Both PDBs have the name (tc_register.obj).
#pragma optimize("s", on)
#include "engine/CObstacleNavigatorExternalInterface.h"

std::vector<const CSteeringAgent*>* CObstacleNavigatorExternalInterface::GetPNavigatorObstacles()
{
    return 0;
}
