// CRegionConnectionGraph::GetNextRegionOnWayToRegion(long fromRegion, long toRegion) -- find the graph node of the start region and ask it for the next region towards the target (-1 when the start region is not in the graph)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00828590, length 61 bytes (`ret 8`). Called from 0x004FB4D7.
// Callees: CVectorMap<long, CCountedPointer<CRegionConnectionNode> >::LowerBound(const long&) @ 0x00827B60 (returns the
// element pointer in eax), the node's next-region query @ 0x00828360 (thiscall on the node with the target and the graph;
// manifest "Navigation_SortRegionConnectionTree" is a description).
// Layout: Ego_r.pdb CRegionConnectionGraph: GraphNodes (CVectorMap) at +0x00 -- the vector's first/last at +0x00/+0x04;
// each element is {long key, CCountedPointer<CRegionConnectionNode>} with the node object at +4.
// Shape: the map's inline `find` -- LowerBound on the key's own argument slot (`lea eax,[esp+8]`), then
// `(it == end || key < it->first) ? end : it` (signed: `jge`) -- and the caller's test on the same end register, written
// `if (it != end) return ...; return -1;` so the found path comes first; the node is reached through the counted pointer's
// inline `operator->` (`mov eax,[eax+4] ; ... mov ecx,eax`; reading `.Object` directly loads straight into ecx).
// Leaf: ?GetNextRegionOnWayToRegion@CRegionConnectionGraph@@QBEJJJ@Z
// Name (P4A round 24, CWorldMap unit; was ?GetNextRegionOnWayToRegion@CRegionConnectionGraph@@QAEJJJ@Z): Ego_r.pdb (0x00731330) / FableWin.pdb
//   (0x027DB2C0) declare it const (QBE); the caller 0x004FB4D0 CWorldMap::GetNextRegionOnRouteTo (itself const) binds that spelling. The node
//   map's LowerBound (0x00827B60, another lane's row) keeps its landed non-const spelling, so the const query reaches it through a const_cast.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members Object->Data, PBlock->Info are the header CCountedPointer's (same offsets).
class CRegionConnectionGraph;

class CRegionConnectionNode { public:
    long GetNextNodeOnWayToRegion(long toRegion, const CRegionConnectionGraph& graph) const;   // 0x00828360 (NF306: Ego_r + FableWin QBE, const reference; was GetNextRegionOnWayToRegion(long, CRegionConnectionGraph*))
};

#include "engine/CCountedPointer.h"

struct SRegionNodeEntry {                               // pair<long, CCountedPointer<CRegionConnectionNode> >
    long                                    first;      // +0x00
    CCountedPointer<CRegionConnectionNode>  second;     // +0x04
};

struct CRegionNodeMap {                                 // CVectorMap<long, CCountedPointer<CRegionConnectionNode> >
    SRegionNodeEntry* m_first;                          // +0x00
    SRegionNodeEntry* m_last;                           // +0x04
    SRegionNodeEntry* m_end;                            // +0x08
    SRegionNodeEntry* LowerBound(const long& key);      // 0x00827B60
    SRegionNodeEntry* Find(const long& key)
    {
        SRegionNodeEntry* it = LowerBound(key);
        return (it == m_last || key < it->first) ? m_last : it;
    }
};

class CRegionConnectionGraph { public:
    CRegionNodeMap GraphNodes;                          // +0x00
    long GetNextRegionOnWayToRegion(long fromRegion, long toRegion) const;
};

long CRegionConnectionGraph::GetNextRegionOnWayToRegion(long fromRegion, long toRegion) const
{
    CRegionNodeMap& nodes = const_cast<CRegionNodeMap&>(GraphNodes);
    SRegionNodeEntry* it = nodes.Find(fromRegion);
    if (it != nodes.m_last)
        return it->second->GetNextNodeOnWayToRegion(toRegion, *this);
    return -1;
}