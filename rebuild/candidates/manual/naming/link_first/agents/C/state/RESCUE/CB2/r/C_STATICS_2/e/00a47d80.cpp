// CNavigatorExternalInterface::RemoveAgentListFromLists(vector<const CSteeringAgent*>* agentList) -- unregister an agent list: find it in the registered lists and erase its node
// Leaf: ?RemoveAgentListFromLists@CNavigatorExternalInterface@@SIXPAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A47D80, length 77 bytes (+3 int3 pad), static `__fastcall` (the list in ecx,
//   plain `ret`).
// Name: Ego_r.pdb, FableWin.pdb, Ego_d.pdb `?RemoveAgentListFromLists@CNavigatorExternalInterface@@SIXPAV?$vector@PBVCSteeringAgent@@...@Z` (name set).
// Global: CNavigatorExternalInterface::AgentLists 0x013D2834 (STLport list<vector<const CSteeringAgent*>*>). Callees: free
//   0x00BFEA14 (the node deallocation).
// Shape: `AgentLists.erase(find(begin, end, agentList));` (the inlined STLport input-iterator find, then the unlink and free),
//   then a second find whose result is discarded (retail repeats the walk after the free: a release-mode check that
//   the list is gone, its comparison compiled away).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ERASE_FORCEINLINE
#define FABLE_RETAIL_CNAVIGATOREXTERNALINTERFACE_AGENTLISTS
#include "engine/CNavigatorExternalInterface.h"

typedef std::list<std::vector<const CSteeringAgent*>*>::iterator AgentListIterator;
inline AgentListIterator Find(AgentListIterator first, AgentListIterator last, std::vector<const CSteeringAgent*>* const& value)   // std::find over the list
{
    while (first != last && *first != value)
        ++first;
    return first;
}

void FABLE_FASTCALL CNavigatorExternalInterface::RemoveAgentListFromLists(std::vector<const CSteeringAgent*>* agentList)
{
    AgentLists.erase(Find(AgentLists.begin(), AgentLists.end(), agentList));
    Find(AgentLists.begin(), AgentLists.end(), agentList);
}
