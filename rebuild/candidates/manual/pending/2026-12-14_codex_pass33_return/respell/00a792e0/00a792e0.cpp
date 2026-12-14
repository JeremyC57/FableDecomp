// Flags: /O2 /Oy /W3
// Leaf: ?ClearNodes@CNavQuadTree@@AAEXXZ
#define FABLE_RETAIL_NAV_QUAD_TREE_BLOCKED_NODE_ACCESS_PASS32
#define FABLE_RETAIL_CNAVQUADTREE_CLEARNODES
#define FABLE_RETAIL_CVECTORMAP_DEALLOCATEMEMORY
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_NAV_QUAD_TREE_BLOCKED_NODE_ACCESS_PASS32
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_NAVQUADTREE_BUILD_LANDED_LEVEL_SIZES
#define FABLE_RETAIL_CNAVQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREENODE_GETLEAF_PASS26
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CNAVQUADTREENODE_RTTI_DECLS
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_GENERATOR_CTOR
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_CNAVSWITCHABLELEAFNODE
#define FABLE_RETAIL_CNAVSWITCHABLELEAFNODE_GENERATOR_CTOR
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_CNAVQUADTREE_GETBLOCKEDNODE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CNavQuadTree.h"
#include "engine/CNavQuadTreeNode.h"
#include "engine/CNavBlockedQuadTreeNode.h"

void CNavQuadTree::ClearNodes()
{
    ConnectorNodes.DeallocateMemory();
    for (unsigned long i = 0; i < NavigationLayers.size(); ++i) {
        CNavigationLayer& layer = NavigationLayers[i];
        CANavQuadTreeNode** end = layer.Nodes.end();
        for (CANavQuadTreeNode** it = layer.Nodes.begin(); it != end; ++it) {
            CANavQuadTreeNode* node = *it;
            if (node && node != &CNavQuadTree::BlockedNode)
                delete node;
        }
        if (layer.Nodes.capacity() > 0) {
            layer.Nodes.clear();
            CArray<CANavQuadTreeNode*> empty;
            layer.Nodes.swap(empty);
        }
    }
}
