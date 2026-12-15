// CNavNavigableLeafNode::MakeRegion(const CNavRegion*, list<CANavQuadTreeNode*>&) -- claim this leaf for the region and queue every neighbour that has no region yet
// Leaf: ?MakeRegion@CNavNavigableLeafNode@@MAE_NPBVCNavRegion@@AAV?$list@PAVCANavQuadTreeNode@@V?$allocator@PAVCANavQuadTreeNode@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A77B00, 123 bytes (+ int3 padding; `ret 8`). Vtable 0x0129DDA4 slot 12.
// Callees: virtual slot 5 GetRegionID (+0x14) on this and on each neighbour, operator new @ 0x00BFEA0E (12-byte STLport list node).
// Shape: STLport `list::push_back` inlined: `end()` read before the node allocation, the value placement-constructed behind a null
//   test of its address, then the four link stores (next, prev, prev->next, head->prev).
// Name: Ego_r.pdb and FableWin.pdb ?MakeRegion@CNavNavigableLeafNode@@MAE_NPBVCNavRegion@@AAV?$list@PAVCANavQuadTreeNode@@V?$allocator@...
//   (protected; STLport `class list`). Was the UAE / U?$list spelling of a row-local model (advisor kit r12: ported onto the shared headers).
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_NAV_BUILD_LEAF_VTABLE_PASS30
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE
#include "engine/CNavNavigableLeafNode.h"

bool CNavNavigableLeafNode::MakeRegion(const CNavRegion* region, std::list<CANavQuadTreeNode*>& nodes)
{
    if (GetRegionID() == 0) {
        PRegion = (CNavRegion*)region;
        for (const CANavQuadTreeNode** it = Neighbours.begin(); it != Neighbours.end(); ++it) {
            CANavQuadTreeNode* neighbour = (CANavQuadTreeNode*)*it;
            if (neighbour->GetRegionID() == 0)
                nodes.push_back(neighbour);
        }
        return true;
    }
    return false;
}
