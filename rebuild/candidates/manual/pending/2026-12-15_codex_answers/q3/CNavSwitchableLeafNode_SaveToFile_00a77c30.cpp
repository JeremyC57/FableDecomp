// Leaf: ?SaveToFile@CNavSwitchableLeafNode@@MBEXAAVCAFile@@ABV?$map@PBVCANavQuadTreeNode@@JU?$less@PBVCANavQuadTreeNode@@@std@@V?$allocator@U?$pair@QBVCANavQuadTreeNode@@J@std@@@3@@std@@_NABVC2DVector@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_CNAVSWITCHABLELEAFNODE
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_CSMALLVECTOR_ITERATORS_PASS23
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE_REGION
#include "engine/CAFile.h"
#include "engine/CNavRegion.h"
#include "stlport/fable_map.h"
#include "engine/CNavSwitchableLeafNode.h"
typedef std::map<const CANavQuadTreeNode*, long> CNodeIndexTable;

void CNavSwitchableLeafNode::SaveToFile(CAFile& file, const CNodeIndexTable& table, bool saveNeighbours, const C2DVector& origin) const
{
    CNavNavigableLeafNode::SaveToFile(file, table, saveNeighbours, origin);
    long count = UniqueIDsOpen.size();
    file.Write(&count, sizeof(count), 0);
    for (const std::pair<unsigned __int64, bool>* it = UniqueIDsOpen.begin(); it != UniqueIDsOpen.end(); ++it)
        file.Write(&it->first, sizeof(it->first), 0);
}
