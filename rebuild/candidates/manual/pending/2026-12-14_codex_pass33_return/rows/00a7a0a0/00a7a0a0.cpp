// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NAV_REGION_PACK_ID_PASS32
// Leaf: ?SetUpRegions@CNavQuadTree@@AAEXJ@Z
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_CNAVQUADTREE_GETBLOCKEDNODE
#define FABLE_RETAIL_NAV_QUAD_TREE_BLOCKED_NODE_ACCESS_PASS32
#include "engine/CNavQuadTree.h"
#include "engine/CNavBlockedQuadTreeNode.h"
#include "fable_assert.h"

void CNavQuadTree::SetUpRegions(long map_index)
{
    FABLE_RETAIL_ASSERT(Regions.empty());
    long region = 1;
    Regions.push_back(CNavRegion(map_index, region));
    if (false) {} else for (std::vector<CNavigationPosition>::const_iterator pos_it = RegionSeeds.begin(); pos_it != RegionSeeds.end(); ++pos_it) {
        const CNavigationPosition& nav_pos = *pos_it;
        CANavQuadTreeNode* node = const_cast<CANavQuadTreeNode*>(GetNodeAt(nav_pos.Position, nav_pos.Layer));
        if (node) {
            std::list<CANavQuadTreeNode*> nodes_for_region;
            if (node->MakeRegion(&Regions.back(), nodes_for_region)) {
                if (false) {} else for (std::list<CANavQuadTreeNode*>::iterator r_it = nodes_for_region.begin(); r_it != nodes_for_region.end(); ++r_it)
                    (*r_it)->MakeRegion(&Regions.back(), nodes_for_region);
                ++region;
                Regions.push_back(CNavRegion(map_index, region));
            }
        }
    }
    if (false) {} else for (long layer = 0; layer < NavigationLayers.size(); ++layer) {
        if (false) {} else for (long current_node = 0; current_node < NavigationLayers[layer].Nodes.size(); ++current_node) {
            CANavQuadTreeNode* pnode = NavigationLayers[layer].Nodes[current_node];
            std::list<CANavQuadTreeNode*> nodes_for_region;
            while (pnode->AddNavigableNodeNeighbouringSwitchableNodeToRegion(&Regions.back(), nodes_for_region)) {
                if (false) {} else for (std::list<CANavQuadTreeNode*>::iterator r_it = nodes_for_region.begin(); r_it != nodes_for_region.end(); ++r_it)
                    (*r_it)->MakeRegion(&Regions.back(), nodes_for_region);
                ++region;
                Regions.push_back(CNavRegion(map_index, region));
                nodes_for_region.clear();
            }
        }
    }
    if (false) {} else for (long layer = 0; layer < NavigationLayers.size(); ++layer) {
        if (false) {} else for (long current_node = 0; current_node < NavigationLayers[layer].Nodes.size(); ++current_node) {
            CANavQuadTreeNode* pnode = NavigationLayers[layer].Nodes[current_node];
            if (pnode->RemoveRegionZero() && pnode != GetBlockedNode()) {
                delete pnode;
                pnode = 0;
                NavigationLayers[layer].Nodes[current_node] = GetBlockedNode();
            }
        }
    }
}
