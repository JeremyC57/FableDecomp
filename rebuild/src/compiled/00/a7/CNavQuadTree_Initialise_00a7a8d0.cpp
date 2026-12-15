// CNavQuadTree::Initialise(const CNavigationAreaInit& init) -- build the quad tree's navigation layers from the area description: copy the
//   topology weights, action points, detailed areas, region seeds and transition points, then one quad-tree layer per navigation layer (at least
//   one), join the layers, verify the transition points and remove unreachable action points
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A7A8D0, 1,665 bytes (`ret 4` ends at 0x00A7AF51, 15 alignment bytes). Name: Ego_r.pdb and FableWin.pdb
//   ?Initialise@CNavQuadTree@@QAEXABVCNavigationAreaInit@@@Z.
// Text: the Codex pass 33 unit (pending/2026-12-14_codex_pass33_return/rows/00a7a8d0, read as text; no Codex script run), landed by advisor kit
//   r14 (RULINGS Q5 kit N3) after the family kits r11 / r12 (the ten vftable slots on their PDB members) and r13 (the two pick-any owners).
//   Kit change to the Codex text: FABLE_RETAIL_NAV_AREA_PAIR_GROW_INLINE is not defined. The leaf is the same instruction for instruction
//   without it (537 lines, capstone v retail), and with it the unit also emitted a 194-byte pick-any copy of
//   vector<pair<unsigned __int64, list<C2DLineF> > >::push_back (the forced overflow expanded inside it) against retail's 59-byte
//   0x00A84FB0 (landed row, which calls _M_insert_overflow 0x00A84C20). Without the opt-in that copy is 59 bytes and pk_all EQ.
#define FABLE_RETAIL_NAV_QUAD_TREE_BLOCKED_NODE_ACCESS_PASS32
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE_REGION
#define FABLE_RETAIL_NAV_LEAF_DTOR_PASS33
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
// CNavQuadTree::Initialise builds the navigation layers and removes unreachable action points.
// Leaf: ?Initialise@CNavQuadTree@@QAEXABVCNavigationAreaInit@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Inline-budget: the two pair copies stay calls, but the three range templates expand element construction.
#define FABLE_RETAIL_NAV_LAYER_PAIRS_PASS33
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

static const float MAX_NODE_SIZE = 32.0f;

void CNavQuadTree::Initialise(const CNavigationAreaInit& init)
{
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
            CNavQuadTreeNode* root = new CNavQuadTreeNode(quad_pos, 0, (unsigned char)nav_layer_init, *this, node_type, switchable_data_not_used_at_this_level);
            const ENavQuadTreeNodeType root_type = node_type;
            nodes[c1] = root;
            if (root_type == NAV_QUAD_TREE_BLOCKED_NODE) {
                FABLE_RETAIL_ASSERT(nodes[c1] != GetBlockedNode());
                delete nodes[c1];
                nodes[c1] = GetBlockedNode();
            } else if (root_type == NAV_QUAD_TREE_NAVIGABLE_NODE) {
                FABLE_RETAIL_ASSERT(nodes[c1] != GetBlockedNode());
                unsigned char preferability_cost = GetPreferabilityCostForNode(nodes[c1]);
                delete nodes[c1];
                nodes[c1] = new CNavNavigableLeafNode(quad_pos, 0, (unsigned char)nav_layer_init, preferability_cost);
            } else {
                FABLE_RETAIL_ASSERT(root_type == NAV_QUAD_TREE_NON_LEAF_NODE);
            }
            if ((c1 + 1) % trees_wide == 0) {
                quad_pos.X = MapPos.X + MAX_NODE_SIZE * 0.5f;
                quad_pos.Y += MAX_NODE_SIZE;
            } else {
                quad_pos.X += MAX_NODE_SIZE;
            }
            ++c1;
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
    Initialising = false;
}
