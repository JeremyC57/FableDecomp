// CNavQuadTreeNode::AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion* region, CNavNodeList& list) -- true when any child (+0x10..+0x1c, slot 13 with (region, list)) adds a navigable node neighbouring a switchable one to the region; the fourth child's answer is returned as is
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A76010, length 80 bytes.
// Leaf: ?AddNavigableNodeNeighbouringSwitchableNodeToRegion@CNavQuadTreeNode@@MAE_NPBVCNavRegion@@AAV?$list@PAVCANavQuadTreeNode@@V?$allocator@PAVCANavQuadTreeNode@@@std@@@std@@@Z
// Shape: the region in ebx, the list in edi, `this` in esi, the first three results merged into one `mov al,1` exit, the fourth call's al returned directly, `ret 8`.
// Model: the shared headers; children 0..3 are TLNode, TRNode, BLNode, BRNode.
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_CNAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CANAVQUADTREENODE_GENERATOR_CTOR
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CANAVQUADTREENODE_FRIENDNODE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CNavQuadTreeNode.h"

bool CNavQuadTreeNode::AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion* region, std::list<CANavQuadTreeNode*>& list)
{
    if (TLNode->AddNavigableNodeNeighbouringSwitchableNodeToRegion(region, list))
        return true;
    if (TRNode->AddNavigableNodeNeighbouringSwitchableNodeToRegion(region, list))
        return true;
    if (BLNode->AddNavigableNodeNeighbouringSwitchableNodeToRegion(region, list))
        return true;
    return BRNode->AddNavigableNodeNeighbouringSwitchableNodeToRegion(region, list);
}
