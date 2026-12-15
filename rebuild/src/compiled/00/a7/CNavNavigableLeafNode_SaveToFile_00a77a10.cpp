// CNavNavigableLeafNode::SaveToFile(CAFile&, const map<const CANavQuadTreeNode*, long>&, bool, const C2DVector&) const -- save the base node,
//   then the region ID (low 16 bits, 0 without a region), the preferability cost byte, the neighbour count and each neighbour's index from
//   the node table.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A77A10, 226 bytes (+ int3 padding; `ret 10h`). Protected virtual (MBE) slot 21.
// Callees: CANavQuadTreeNode::SaveToFile @ 0x00A778D0 (qualified base call, field +0x1C), CAFile::Write (virtual slot 4, +0x10).
// Advisor kit r22 (2026-12-15): ported onto the shared headers (engine/CNavNavigableLeafNode.h, engine/CNavRegion.h, engine/CAFile.h,
//   stlport/fable_map.h), replacing the row-local CAFile / map / CSmallVector models r12 left (HEADER_POLICY). Text: Codex's 2026-12-15
//   answer q3 (pending/2026-12-15_codex_answers/q3/), read as text. No header edit: the nav header's CSmallVector exposes const begin / end
//   under FABLE_RETAIL_CSMALLVECTOR_ITERATORS_PASS23 and size under FABLE_RETAIL_FLYER_RANDOM_PASS29 (signed byte count, 8-byte layout, as
//   the Ego_r type record); FABLE_RETAIL_STLP_TREE_CONSTFIND keeps the tree walk inline. With the size accessor the leaf is 226 bytes;
//   end - begin gave 241 (Codex). The count and each index go through an inline by-value WriteLong, as the landed text did (r12 grade note:
//   its parameter is what VC homes in the dead bool slot).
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
