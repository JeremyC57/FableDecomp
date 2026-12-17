// CObstacleNavigatorExternalInterface::GetNavigatorObstacles() const: vftable slot of CObstacleNavigatorExternalInterface (retail RTTI).
// Leaf: ?GetNavigatorObstacles@CObstacleNavigatorExternalInterface@@UBEABV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@XZ
// Naming (PLAN5 agent A, E3): was a local stand-in class returning &this[+0x08]; the member is DummyAgentList (+0x08, engine header).
#include "engine/CObstacleNavigatorExternalInterface.h"
const std::vector<CSteeringAgent const *,std::allocator<CSteeringAgent const *> >& CObstacleNavigatorExternalInterface::GetNavigatorObstacles() const { return DummyAgentList; }
