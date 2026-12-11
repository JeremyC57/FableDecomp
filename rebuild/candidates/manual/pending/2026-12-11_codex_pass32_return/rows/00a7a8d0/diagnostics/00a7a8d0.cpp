#define FABLE_RETAIL_STLP_VECTOR_CHECKED_SUBSCRIPT_PASS26
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
// CNavQuadTree::Initialise builds the navigation layers and removes unreachable action points.
// Leaf: ?Initialise@CNavQuadTree@@QAEXABVCNavigationAreaInit@@@Z
// Flags: /Gr
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_CNAVQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREENODE_GETLEAF_PASS26
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CNAVQUADTREENODE_RTTI_DECLS
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_GENERATOR_CTOR
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_CNAVQUADTREE_GETBLOCKEDNODE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_NAV_AREA_INITIALISE_PASS30
#define FABLE_RETAIL_CNAVQUADTREE_JOINNAVIGATIONLAYERS
#define FABLE_RETAIL_CNAVQUADTREE_VERIFYTRANSITIONPOINTS
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE_GENERATOR_CTOR
#define FABLE_RETAIL_NAV_BUILD_LEAF_VTABLE_PASS30
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_NAV_AREA_LAYER_PUSH
#define FABLE_RETAIL_NAV_AREA_LAYER_BODY
#define FABLE_RETAIL_NAV_AREA_COPY_PAIR
#define FABLE_RETAIL_NAV_AREA_PAIR_BODY
#define FABLE_RETAIL_NAV_AREA_ERASE_COPY
#define FABLE_RETAIL_NAV_AREA_POSITION_BODY
#define FABLE_RETAIL_NAV_AREA_RAW_PAIR_COPY
#define FABLE_RETAIL_NAV_AREA_PAIR_GROW
#define FABLE_RETAIL_NAV_AREA_PAIR_GROW_INLINE
#define FABLE_RETAIL_NAV_AREA_PAIR_PUSH
#define FABLE_RETAIL_NAV_AREA_PAIR_PUSH_INLINE
#define FABLE_RETAIL_NAV_AREA_FILL_NODES
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "engine/CNavQuadTree.h"
#include "engine/CNavQuadTreeNode.h"
#include "engine/CNavBlockedQuadTreeNode.h"
#include "engine/CNavNavigableLeafNode.h"
#include "engine/CNavigationAreaInit.h"
#include "engine/CNavAreaInitialiseContainers.inl"
#include "engine/GFGetTime.h"
#include "fable_assert.h"

#ifdef _DEBUG
#include "navigation_diagnostics.h"
#endif

static const float MAX_NODE_SIZE = 32.0f;

void CNavQuadTree::Initialise(const CNavigationAreaInit& init)
{
#ifdef _DEBUG
    unsigned long mem_used1 = 0;
#endif
    Initialising = true;
    double start_time = GFGetTime();
    FABLE_RETAIL_ASSERT(Initialised);
    TopologyWeights = init.TopologyWeights;
    ActionPoints = init.ActionPoints;
    DetailedAreas = init.DetailedAreas;
    RegionSeeds = init.NavRegionSeeds;
    TransitionPoints = init.TransitionPoints;
    NavigationLayers.clear();
    if (RegionSeeds.empty()) {
        Initialising = false;
        return;
    }
    const long trees_wide = (long)(MapWidth / MAX_NODE_SIZE);
    const long trees_high = (long)(MapHeight / MAX_NODE_SIZE);
    NavigationLayers.reserve(init.NavigationLayers.size());
    for (long nav_layer_init = 0; nav_layer_init < init.NavigationLayers.size() || nav_layer_init == 0; ++nav_layer_init) {
        C2DVector quad_pos(MapPos.X + MAX_NODE_SIZE * 0.5f, MapPos.Y + MAX_NODE_SIZE * 0.5f);
        NavigationLayers.push_back(CNavigationLayer());
        if (nav_layer_init < init.NavigationLayers.size()) {
            InitialiseLines(NavigationLayers[nav_layer_init].LineLists, init.NavigationLayers[nav_layer_init].LineList);
            for (long c1 = 0; c1 < init.NavigationLayers[nav_layer_init].SwitchableBlockages.size(); ++c1) {
                const CNavigationAreaUpdate::CSwitchableBlockage& switchable_blockage = init.NavigationLayers[nav_layer_init].SwitchableBlockages[c1];
                NavigationLayers[nav_layer_init].SwitchableLineLists.Insert(switchable_blockage.UniqueID, switchable_blockage.LineList);
            }
            NavigationLayers[nav_layer_init].SwitchableLineLists.Update();
        }
        CArray<CANavQuadTreeNode*>& nodes = NavigationLayers[nav_layer_init].Nodes;
        nodes.resize(trees_wide * trees_high, (CANavQuadTreeNode*)0);
        for (long c1 = 0; c1 < nodes.size();) {
            ENavQuadTreeNodeType node_type = NAV_QUAD_TREE_NON_LEAF_NODE;
            std::vector<unsigned __int64> switchable_data_not_used_at_this_level;
            nodes[c1] = new CNavQuadTreeNode(quad_pos, 0, (unsigned char)nav_layer_init, *this, node_type, switchable_data_not_used_at_this_level);
            if (node_type == NAV_QUAD_TREE_BLOCKED_NODE) {
                FABLE_RETAIL_ASSERT(nodes[c1] != GetBlockedNode());
                delete nodes[c1];
                nodes[c1] = GetBlockedNode();
            } else if (node_type == NAV_QUAD_TREE_NAVIGABLE_NODE) {
                FABLE_RETAIL_ASSERT(nodes[c1] != GetBlockedNode());
                unsigned char preferability_cost = GetPreferabilityCostForNode(nodes[c1]);
                delete nodes[c1];
                nodes[c1] = new CNavNavigableLeafNode(quad_pos, 0, (unsigned char)nav_layer_init, preferability_cost);
            } else {
                FABLE_RETAIL_ASSERT(node_type == NAV_QUAD_TREE_NON_LEAF_NODE);
            }
            ++c1;
            if (c1 % trees_wide == 0) {
                quad_pos.X = MapPos.X + MAX_NODE_SIZE * 0.5f;
                quad_pos.Y += MAX_NODE_SIZE;
            } else {
                quad_pos.X += MAX_NODE_SIZE;
            }
        }
        CalculateNeighbours(nodes);
    }
    JoinNavigationLayers();
    SetUpRegions(MapIndex);
#ifdef _DEBUG
    VerifyTransitionPoints();
#endif
    for (std::vector<CNavigationPosition>::iterator ap_it = ActionPoints.begin(); ap_it != ActionPoints.end();) {
        if (!IsActionPointReachable(*ap_it))
            ap_it = ActionPoints.erase(ap_it);
        else
            ++ap_it;
    }
    unsigned long no_of_nodes, no_of_blocked_nodes, no_of_leaf_nodes, no_of_other_nodes;
    unsigned long mem_usage = GetMemoryUsage(no_of_nodes, no_of_blocked_nodes, no_of_leaf_nodes, no_of_other_nodes);
#ifdef _DEBUG
    GFOutputDebugString("In total, there are " + GFIntToCharString(no_of_nodes)
        + " quad tree nodes, which take up " + GFIntToCharString(mem_usage)
        + " bytes. Of these, " + GFIntToCharString(no_of_leaf_nodes)
        + " are non-blocked leaf nodes and " + GFIntToCharString(no_of_other_nodes)
        + " are non-leaf nodes.");
    GFOutputDebugString("\n");
    GFOutputDebugString("Setting up quad tree took " + GFFloatToCharString(GFGetTime() - start_time, 6) + " seconds.");
    GFOutputDebugString("\n");
    unsigned long mem_used2 = 0;
    GFOutputDebugString("Quad tree update took " + GFUIntToCharString(mem_used2 - mem_used1) + " bytes.");
    GFOutputDebugString("\n");
#endif
    Initialising = false;
}
