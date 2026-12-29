// CObstacleNavigatorExternalInterface::GetNavigatorObstacles(): vftable slot of CObstacleNavigatorExternalInterface (retail RTTI).
// Leaf: ?GetNavigatorObstacles@CObstacleNavigatorExternalInterface@@UAEAAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@XZ
// Naming (PLAN5 agent A, E3): was a local stand-in class returning &this[+0x08]; the member is DummyAgentList (+0x08, engine header).
// Size mode: 0x004DF47B is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#include "engine/CObstacleNavigatorExternalInterface.h"
std::vector<CSteeringAgent const *,std::allocator<CSteeringAgent const *> >& CObstacleNavigatorExternalInterface::GetNavigatorObstacles() { return DummyAgentList; }
