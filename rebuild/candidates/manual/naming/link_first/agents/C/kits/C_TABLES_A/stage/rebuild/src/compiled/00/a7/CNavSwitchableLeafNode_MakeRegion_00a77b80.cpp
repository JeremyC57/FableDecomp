// CNavSwitchableLeafNode::MakeRegion(const CNavRegion*, list<CANavQuadTreeNode*>&) -- claim an unassigned switchable leaf for the region being flooded and queue every unassigned switchable neighbour on the open list
// Leaf: ?MakeRegion@CNavSwitchableLeafNode@@MAE_NPBVCNavRegion@@AAV?$list@PAVCANavQuadTreeNode@@V?$allocator@PAVCANavQuadTreeNode@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A77B80, 168 bytes (+ int3 padding; `ret 8`). Protected virtual (MAE) slot 12 of the
//   CNavSwitchableLeafNode vtable 0x0129DE04.
// Callees: virtual slots 1 GetNeighbours (+4, 0x00A7F2A0 `lea eax,[ecx+0x14]`), 5 GetRegionID (+0x14, 0x00A75BE0) and 6 GetNodeType
//   (+0x18; the switchable leaf's 0x00A84E00 returns 3); operator new 0x00BFEA0E for the 12-byte STLport list node.
// Layout = Ego_r.pdb: CANavQuadTreeNode {vptr, Position +4, QuadTreeLevel +0xc, NavLayer +0xd, LeafNode +0xe, Blocked +0xf};
//   CNavNavigableLeafNode {PRegion +0x10, Neighbours +0x14 (CSmallVector: data +0, signed char size +4)}.
// Shape: a node that already has a region ID refuses; otherwise PRegion is set and Blocked cleared (VC reuses the zero in al).
//   The neighbour walk takes begin() once and re-calls GetNeighbours() for every end() test; push_back is the inline STLport
//   insert(end(), x): node from the allocator (operator new), placement-constructed value, linked before the header.
// Name: Ego_r.pdb and FableWin.pdb (STLport `class allocator`).
#define FABLE_RETAIL_CNAVSWITCHABLELEAFNODE
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_NAV_BUILD_LEAF_VTABLE_PASS30
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE
#include "engine/CNavSwitchableLeafNode.h"

bool CNavSwitchableLeafNode::MakeRegion(const CNavRegion* region, std::list<CANavQuadTreeNode*>& nodes)
{
    if (GetRegionID() == 0) {
        PRegion = (CNavRegion*)region;
        Blocked = false;
        for (const CANavQuadTreeNode** it = GetNeighbours()->begin(); it != GetNeighbours()->end(); ++it) {
            CANavQuadTreeNode* neighbour = (CANavQuadTreeNode*)*it;
            if (neighbour->GetRegionID() == 0 && neighbour->GetNodeType() == 3)
                nodes.push_back(neighbour);
        }
        return true;
    }
    return false;
}
