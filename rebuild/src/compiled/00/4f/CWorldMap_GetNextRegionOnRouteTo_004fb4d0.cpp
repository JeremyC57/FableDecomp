// CWorldMap::GetNextRegionOnRouteTo(long from, long to) const -- the next region on the way from one region to another, through the region
//   connection graph; -1 while there is no graph
// Leaf: ?GetNextRegionOnRouteTo@CWorldMap@@QBEJJJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004FB4D0: PRegionGraph.Data (+0x44) tested, then a tail call of
//   CRegionConnectionGraph::GetNextRegionOnWayToRegion 0x00828590 with both arguments, else `or eax,-1`.
// Name (P4A round 24, CWorldMap unit; was ?M@S@@QAEHHH@Z on a padded stand-in S): Ego_r.pdb (0x004CECE0) / FableWin.pdb (0x01C8B1F0)
//   ?GetNextRegionOnRouteTo@CWorldMap@@QBEJJJ@Z, declared by engine/CWorldMap.h (FABLE_RETAIL_MINIMAP_REGION_EXIT_MARKERS_PASS30); the landed
//   caller 0x007021F0 binds that spelling here. The callee is Ego_r / FableWin ?GetNextRegionOnWayToRegion@CRegionConnectionGraph@@QBEJJJ@Z
//   (no shared CRegionConnectionGraph header: the class is declared here with that one member).
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_MINIMAP_REGION_EXIT_MARKERS_PASS30
#include "engine/CWorldMap.h"

class CRegionConnectionGraph {
public:
    long GetNextRegionOnWayToRegion(long fromRegion, long toRegion) const;   // 0x00828590
};

long CWorldMap::GetNextRegionOnRouteTo(long from, long to) const
{
    if (!PRegionGraph.IsNull())
        return PRegionGraph->GetNextRegionOnWayToRegion(from, to);
    return -1;
}
