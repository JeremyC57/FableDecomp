// CNavQuadTree::SetUpRegions(long map_index) -- region 1, then one region per seed position whose node makes a region (flood through the
//   nodes it collects), then one per navigable node neighbouring a switchable node, then nodes left in region zero are freed and replaced
//   by the shared blocked node.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A7A0A0, 1,222 bytes, /O2 (Ego_r.pdb ?SetUpRegions@CNavQuadTree@@AAEXJ@Z, private).
// Advisor kit r25 (2026-12-15): Codex's 2026-12-15 Q1 text (review_only/00a7a0a0.cpp), read as text. The CNavRegion(map_index, region)
//   temporaries expand the header's PASS32 body, the one text of the owner 0x00A78680 and of LoadFromFile 0x00A7AF60 (kit r25 README: the
//   2026-12-08 block's two-bodies premise). map_index is shifted at 0x00A7A0C6; the ORs are at 0x00A7A0CD (region 1), 0x00A7A1D6 and
//   0x00A7A35B (the counter, masked at 0x00A7A1D1 / 0x00A7A355). The `if (false) {} else for` spelling is the VC6 for-scope form the
//   landed nav rows use.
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
