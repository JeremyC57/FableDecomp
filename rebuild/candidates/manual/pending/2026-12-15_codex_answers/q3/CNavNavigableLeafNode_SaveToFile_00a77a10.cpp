// Leaf: ?SaveToFile@CNavNavigableLeafNode@@MBEXAAVCAFile@@ABV?$map@PBVCANavQuadTreeNode@@JU?$less@PBVCANavQuadTreeNode@@@std@@V?$allocator@U?$pair@QBVCANavQuadTreeNode@@J@std@@@3@@std@@_NABVC2DVector@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_FLYER_RANDOM_PASS29
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_CSMALLVECTOR_ITERATORS_PASS23
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE_REGION
#include "engine/CAFile.h"
#include "engine/CNavRegion.h"
#include "stlport/fable_map.h"
#include "engine/CNavNavigableLeafNode.h"
typedef std::map<const CANavQuadTreeNode*, long> CNodeIndexTable;

static inline void WriteLong(CAFile& file, long v) { file.Write(&v, sizeof(v), 0); }
void CNavNavigableLeafNode::SaveToFile(CAFile& file, const CNodeIndexTable& table, bool saveNeighbours, const C2DVector& origin) const
{
    CANavQuadTreeNode::SaveToFile(file, table, saveNeighbours, origin);
    long regionID;
    if (PRegion)
        regionID = PRegion->RegionID & 0xffff;
    else
        regionID = 0;
    file.Write(&regionID, sizeof(regionID), 0);
    file.Write(&PreferabilityCost, sizeof(PreferabilityCost), 0);
    WriteLong(file, Neighbours.size());
    for (const CANavQuadTreeNode* const* it = Neighbours.begin(); it != Neighbours.end(); ++it) {
        const CANavQuadTreeNode* neighbour = *it;
        WriteLong(file, table.find(neighbour)->second);
    }
}
