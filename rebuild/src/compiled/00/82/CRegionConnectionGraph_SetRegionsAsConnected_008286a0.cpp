// CRegionConnectionGraph::SetRegionsAsConnected(long region1, long region2, bool connected) -- mark two regions as (dis)connected in both directions: each one's graph node adds or drops the other
// Leaf: ?SetRegionsAsConnected@CRegionConnectionGraph@@QAEXJJ_N@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members Object->Data, PBlock->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008286A0, 101 bytes (+11 int3), thiscall `ret 0Ch`.
// Identity: Ego_r.pdb name set ?SetRegionsAsConnected@CRegionConnectionGraph@@QAEXJJ_N@Z; it calls
//   CRegionConnectionNode::SetAsConnectedToRegion (QAEXJ_N) @ 0x008285D0 twice. The catalog label
//   "Navigation_ConnectRegionsInGraph" is descriptive.
// Callees: CVectorMap<long, CCountedPointer<CRegionConnectionNode> >::LowerBound(const long&) @ 0x00827B00 (the non-const
//   twin of the 0x00827B60 the landed GetNextRegionOnWayToRegion 0x00828590 calls), SetAsConnectedToRegion @ 0x008285D0.
// Layout: Ego_r.pdb CRegionConnectionGraph: GraphNodes (CVectorMap) at +0 -- vector first/last at +0/+4; each element
//   {long key, CCountedPointer<CRegionConnectionNode>} with the node object at +4.
// Shape: two inline map finds -- LowerBound on the key's own argument slot, then `(it == end || key < it->first) ? end
//   : it` (signed `jge`) -- each followed by `if (it != end) it->second->SetAsConnectedToRegion(other, connected);`.
//   The region ids and the flag live in ebp/edi/ebx only with a same-TU noinline LowerBound body (below).
// B_SH_FIND_LONG (2026-12-22): the map of the connection graph is CVectorMap<long, CCountedPointer<CRegionConnectionNode> > and binds LowerBound (0x00827B00, const 0x00827B60) by its PDB name. Bytes unchanged.
class CRegionConnectionNode { public:
    void SetAsConnectedToRegion(long region, bool connected);   // 0x008285D0
};

#include "engine/CCountedPointer.h"

#include "engine/CVectorMap.h"

class CRegionConnectionGraph { public:
    CVectorMap<long, CCountedPointer<CRegionConnectionNode> > GraphNodes;   // +0x00
    void SetRegionsAsConnected(long region1, long region2, bool connected);
};

void CRegionConnectionGraph::SetRegionsAsConnected(long region1, long region2, bool connected)
{
    CVectorMap<long, CCountedPointer<CRegionConnectionNode> >::iterator it = GraphNodes.Find(region1);
    if (it != GraphNodes.end())
        it->second->SetAsConnectedToRegion(region2, connected);
    it = GraphNodes.Find(region2);
    if (it != GraphNodes.end())
        it->second->SetAsConnectedToRegion(region1, connected);
}