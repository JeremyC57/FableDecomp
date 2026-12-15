// CNavNavigableLeafNode::AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion*, list<CANavQuadTreeNode*>&) -- if this leaf has no region yet and one of its neighbours is a switchable node that has one, grow the region over this leaf
// Leaf: ?AddNavigableNodeNeighbouringSwitchableNodeToRegion@CNavNavigableLeafNode@@MAE_NPBVCNavRegion@@AAV?$list@PAVCANavQuadTreeNode@@V?$allocator@PAVCANavQuadTreeNode@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A76490, 105 bytes (+ int3 padding; `ret 8`). Vtable 0x0129DDA4 slot 13.
// Callees: virtual slots 5 GetRegionID (+0x14), 6 GetNodeType (+0x18, 3 = switchable) and 12 MakeRegion (+0x30).
// Layout = Ego_r.pdb: CANavQuadTreeNode (vptr, Position, level/layer/leaf/blocked bytes; 0x10) + PRegion +0x10, Neighbours +0x14
//   (CSmallVector<const CANavQuadTreeNode*, 8>: data +0, signed char size +4), PreferabilityCost +0x1c.
// Shape: the neighbour walk uses inline begin()/end() (end recomputed every iteration from the size byte); the region is grown
//   with MakeRegion and the result ignored (`mov al,1`).
// Name: Ego_r.pdb and FableWin.pdb ?AddNavigableNodeNeighbouringSwitchableNodeToRegion@CNavNavigableLeafNode@@MAE_NPBVCNavRegion@@AAV?$list@...
//   (protected; STLport `class list` / `class allocator`). Was the UAE / U?$list spelling of a row-local model (advisor kit r12: ported onto
//   the shared headers).
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_NAV_BUILD_LEAF_VTABLE_PASS30
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE
#include "engine/CNavNavigableLeafNode.h"

bool CNavNavigableLeafNode::AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion* region, std::list<CANavQuadTreeNode*>& nodes)
{
    if (GetRegionID() == 0) {
        for (const CANavQuadTreeNode** it = Neighbours.begin(); it != Neighbours.end(); ++it) {
            const CANavQuadTreeNode* neighbour = *it;
            if (neighbour->GetNodeType() == NAV_NODE_SWITCHABLE && neighbour->GetRegionID() != 0) {
                MakeRegion(region, nodes);
                return true;
            }
        }
    }
    return false;
}
