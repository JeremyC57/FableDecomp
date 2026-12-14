// Leaf: ?CalculateNeighbours@CNavQuadTree@@ABEXAAV?$vector@PAVCANavQuadTreeNode@@V?$allocator@PAVCANavQuadTreeNode@@@std@@@std@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_NAV_AREA_INITIALISE_PASS30
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "engine/CNavQuadTree.h"

void CNavQuadTree::CalculateNeighbours(std::vector<CANavQuadTreeNode*>& nodes) const
{
    unsigned long width = static_cast<unsigned long>(MapWidth * 0.03125f);
    for (unsigned long i=0; i<nodes.size(); ) {
        CANavQuadTreeNode* node=nodes[i];
        node->CalculateChildrenNeighbours();
        ++i;
        if (i % width != 0)
            node->SetUpNeighbours(static_cast<ENavQuadTreeNeighbours>(2),nodes[i]);
        if (i>width)
            node->SetUpNeighbours(static_cast<ENavQuadTreeNeighbours>(1),nodes[i-width-1]);
    }
}
