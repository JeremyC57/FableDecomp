// CRegionConnectionNode::GetNextNodeOnWayToRegion(long toRegion, const CRegionConnectionGraph& graph) const -- breadth-first search over the region connection graph from this node: returns the first region to step into on the way to toRegion (toRegion itself when it is a direct neighbour, -1 when this is the target or it cannot be reached)
// Leaf: ?GetNextNodeOnWayToRegion@CRegionConnectionNode@@QBEJJABVCRegionConnectionGraph@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members Object->Data, PBlock->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00828360, 555 bytes, thiscall `ret 8`.
// Identity: Ego_r.pdb ?GetNextNodeOnWayToRegion@CRegionConnectionNode@@QBEJJABVCRegionConnectionGraph@@@Z (the debug
//   build's 0x00731060); the only caller is CRegionConnectionGraph::GetNextRegionOnWayToRegion 0x00828590 (landed). The
//   catalog's "Navigation_SortRegionConnectionTree" is descriptive.
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 (the STLport list's node allocator), CVectorMap<long,
//   CCountedPointer<CRegionConnectionNode> >::LowerBound(const long&) 0x00827B60, the list destructor 0x00827E40 (out of
//   line at the first-loop return only).
// Globals: the search stamp 0x013847BC (referenced by this function only). It must have external linkage: as a
//   file-scope `static` VC7.1 re-reads it at every use of the second loop and keeps the index in ebp; as an ordinary
//   global it is promoted to ebp across the inner loop (re-read after push_back's malloc) and the index spills.
// Layout: Ego_r.pdb CRegionConnectionNode with the retail 12-byte STLport vector: RegionID +0, Connections +4,
//   MostRecentSearchID +0x10, FirstNodeInSearch +0x14 (the landed SetAsConnectedToRegion 0x008285D0 model); the graph
//   is the landed 0x00828590 CVectorMap model (first/last +0/+4, 12-byte {key, CCountedPointer} entries).
// Shape: a local STLport list<const CRegionConnectionNode*> as the BFS queue (the sentinel built in a register and
//   stored last), the graph's private inline GetRegionNode (find + `(it == end || key < it->first) ? end : it` + the
//   counted pointer's object), push_back = insert(end(), x) through create_node (placement null test), pop_front =
//   erase(begin()). LowerBound must be a same-TU body (noinline, the real binary-search shape): VC7.1 then knows the
//   call writes no memory and keeps the key and the search stamp in registers across it (an extern declaration
//   re-reads the key from its frame slot). The STLport ~_List_base (clear + `if (p) free(p)`) goes out of line at the
//   first-loop return only (0x00827E40) and inline at the other two exits, where the sentinel's null test drops.
// B_SH_FIND_LONG (2026-12-22): the row-local list, vector and map are replaced by the shared headers; the map of the connection graph is CVectorMap<long, CCountedPointer<CRegionConnectionNode> > and binds LowerBound (0x00827B00, const 0x00827B60) by its PDB name. Bytes unchanged.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CVectorMap.h"

class CRegionConnectionNode;

class CRegionConnectionGraph {
public:
    CVectorMap<long, CCountedPointer<CRegionConnectionNode> > GraphNodes;   // +0x00
    const CRegionConnectionNode* GetRegionNode(long region) const
    {
        CVectorMap<long, CCountedPointer<CRegionConnectionNode> >::const_iterator it = GraphNodes.Find(region);
        if (it == GraphNodes.end())
            return 0;
        return it->second.Get();
    }
};

class CRegionConnectionNode {
public:
    long              RegionID;                         // +0x00
    std::vector<long> Connections;                      // +0x04
    mutable long      MostRecentSearchID;               // +0x10
    mutable long      FirstNodeInSearch;                // +0x14
    long GetNextNodeOnWayToRegion(long toRegion, const CRegionConnectionGraph& graph) const;
};

extern long g_RegionSearchID;                          // 0x013847BC (first value 1)

long CRegionConnectionNode::GetNextNodeOnWayToRegion(long toRegion, const CRegionConnectionGraph& graph) const
{
    if (RegionID == toRegion)
        return -1;
    ++g_RegionSearchID;
    std::list<const CRegionConnectionNode*> queue;
    MostRecentSearchID = g_RegionSearchID;
    FirstNodeInSearch = 0;
    for (unsigned int i = 0; i < Connections.size(); ++i) {
        const CRegionConnectionNode* node = graph.GetRegionNode(Connections[i]);
        if (node != 0) {
            if (node->RegionID == toRegion)
                return toRegion;
            node->MostRecentSearchID = g_RegionSearchID;
            node->FirstNodeInSearch = node->RegionID;
            queue.push_back(node);
        }
    }
    while (!queue.empty()) {
        const CRegionConnectionNode* cur = queue.front();
        for (unsigned int i = 0; i < cur->Connections.size(); ++i) {
            const CRegionConnectionNode* node = graph.GetRegionNode(cur->Connections[i]);
            if (node != 0 && node->MostRecentSearchID != g_RegionSearchID) {
                if (node->RegionID == toRegion)
                    return cur->FirstNodeInSearch;
                node->MostRecentSearchID = g_RegionSearchID;
                node->FirstNodeInSearch = cur->FirstNodeInSearch;
                queue.push_back(node);
            }
        }
        queue.pop_front();
    }
    return -1;
}