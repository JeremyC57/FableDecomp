// `dynamic initializer for 'CNavigatorExternalInterface::AgentLists'' (0x013D2834) -- builds the empty STLport list; registers the exit destructor 0x0122AAA0 with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01224320, 31 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb have `dynamic initializer for 'CNavigatorExternalInterface::AgentLists'' (lib_navigator_base.obj); second source: the landed 0x00A47D80 RemoveAgentListFromLists erases from it.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CNAVIGATOREXTERNALINTERFACE_AGENTLISTS
#include "engine/CNavigatorExternalInterface.h"

std::list<std::vector<const CSteeringAgent*>*> CNavigatorExternalInterface::AgentLists;    // 0x013D2834
