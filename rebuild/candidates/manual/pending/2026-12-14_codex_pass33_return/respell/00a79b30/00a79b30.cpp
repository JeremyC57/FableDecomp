#define FABLE_RETAIL_NAV_QUAD_TREE_BLOCKED_NODE_ACCESS_PASS32
// 00A79B30 CNavQuadTreeNode::Initialise
// Leaf: ?Initialise@CNavQuadTreeNode@@IAEXABVCNavQuadTree@@AAW4ENavQuadTreeNodeType@@AAV?$vector@_KV?$allocator@_K@std@@@std@@@Z
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A79B30, 1381 bytes. Recursive quad-tree build step: decide this node's type, or split it into four
//   children (each built through the inline CNavQuadTreeNode constructor, which calls back into Initialise) and wrap each finished child
//   as the shared blocked node, a switchable leaf or a navigable leaf.
// Names: self Ego_r.pdb / FableWin.pdb; every callee in its PDB spelling (engine headers): GoToHigherDetail 0x00A76640, IsAreaClear
//   0x00A78E20, IsAreaAllSamePreferability 0x00A76CC0, GetPreferabilityCostForNode 0x00A76E00, Set{TL,TR,BL,BR}Node 0x00A75CA0..0x00A75D60,
//   the leaf constructors 0x00A76A30 / 0x00A79930, CANavQuadTreeNode ctor 0x00A76370. Data: 0x0129DCAC through the header's GetSize under
//   the landed descriptive g_QuadTreeLevelSizes (FABLE_RETAIL_NAVQUADTREE_BUILD_LANDED_LEVEL_SIZES; R-WFM4-3, LEVEL_SIZE is a FOLLOWUPS
//   lead); 0x013D2D2C under the landed CNavQuadTree::BlockedNode spelling (F-M2P2-3).
// Same-TU bodies: engine/CNavQuadTreeBuild.inl (IsAreaClear and its helpers), emitted here as pick-any COMDATs like the landed owner
//   0x00A78E20 (wfm4 NAVQT unit); the inline child constructor's out-of-line copy is the landed 0x00A7A570's.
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
#ifdef _MSC_VER
// Inline-budget: retail expands the recursive child constructor but calls the base constructor at all four sites.
#pragma inline_depth(1)
#endif
#include "engine/CNavQuadTreeNode.h"
#ifdef _MSC_VER
#pragma inline_depth()
#endif

#include "engine/CNavBlockedQuadTreeNode.h"
#include "engine/CNavSwitchableLeafNode.h"
#include "engine/CNavQuadTreeBuild.inl"

void CNavQuadTreeNode::Initialise(const CNavQuadTree& quad_tree, ENavQuadTreeNodeType& type_node_should_be,
                                  std::vector<unsigned __int64>& unique_ids_blocking)
{
    LeafNode = false;
    type_node_should_be = NAV_QUAD_TREE_NAVIGABLE_NODE;
    bool can_split_further = QuadTreeLevel < 5 || (QuadTreeLevel < 6 && GoToHigherDetail(quad_tree.GetDetailedAreas()));
    bool blockage_is_switchable;
    if (!quad_tree.IsAreaClear(this, blockage_is_switchable, unique_ids_blocking) ||
        (can_split_further && !quad_tree.IsAreaAllSamePreferability(this))) {
        if (can_split_further) {
            type_node_should_be = NAV_QUAD_TREE_NON_LEAF_NODE;
            float quarter_size = GetSize() * 0.25f;
            ENavQuadTreeNodeType tl_type = NAV_QUAD_TREE_NON_LEAF_NODE;
            std::vector<unsigned __int64> tl_unique_ids_blocking;
            {
                C2DVector tlpos(Position.X - quarter_size, Position.Y - quarter_size);
                TLNode = new CNavQuadTreeNode(tlpos, QuadTreeLevel + 1, NavLayer, quad_tree, tl_type, tl_unique_ids_blocking);
                switch (tl_type) {
                case NAV_QUAD_TREE_BLOCKED_NODE:
                    SetTLNode(quad_tree.GetBlockedNode());
                    break;
                case NAV_QUAD_TREE_SWITCHABLE_NODE:
                    SetTLNode(new CNavSwitchableLeafNode(tlpos, QuadTreeLevel + 1, NavLayer,
                        quad_tree.GetPreferabilityCostForNode(TLNode), tl_unique_ids_blocking));
                    break;
                case NAV_QUAD_TREE_NAVIGABLE_NODE:
                    SetTLNode(new CNavNavigableLeafNode(tlpos, QuadTreeLevel + 1, NavLayer,
                        quad_tree.GetPreferabilityCostForNode(TLNode)));
                    break;
                }
            }
            ENavQuadTreeNodeType tr_type = NAV_QUAD_TREE_NON_LEAF_NODE;
            std::vector<unsigned __int64> tr_unique_ids_blocking;
            {
                C2DVector trpos(Position.X + quarter_size, Position.Y - quarter_size);
                TRNode = new CNavQuadTreeNode(trpos, QuadTreeLevel + 1, NavLayer, quad_tree, tr_type, tr_unique_ids_blocking);
                switch (tr_type) {
                case NAV_QUAD_TREE_BLOCKED_NODE:
                    SetTRNode(quad_tree.GetBlockedNode());
                    break;
                case NAV_QUAD_TREE_SWITCHABLE_NODE:
                    SetTRNode(new CNavSwitchableLeafNode(trpos, QuadTreeLevel + 1, NavLayer,
                        quad_tree.GetPreferabilityCostForNode(TRNode), tr_unique_ids_blocking));
                    break;
                case NAV_QUAD_TREE_NAVIGABLE_NODE:
                    SetTRNode(new CNavNavigableLeafNode(trpos, QuadTreeLevel + 1, NavLayer,
                        quad_tree.GetPreferabilityCostForNode(TRNode)));
                    break;
                }
            }
            ENavQuadTreeNodeType bl_type = NAV_QUAD_TREE_NON_LEAF_NODE;
            std::vector<unsigned __int64> bl_unique_ids_blocking;
            {
                C2DVector blpos(Position.X - quarter_size, Position.Y + quarter_size);
                BLNode = new CNavQuadTreeNode(blpos, QuadTreeLevel + 1, NavLayer, quad_tree, bl_type, bl_unique_ids_blocking);
                switch (bl_type) {
                case NAV_QUAD_TREE_BLOCKED_NODE:
                    SetBLNode(quad_tree.GetBlockedNode());
                    break;
                case NAV_QUAD_TREE_SWITCHABLE_NODE:
                    SetBLNode(new CNavSwitchableLeafNode(blpos, QuadTreeLevel + 1, NavLayer,
                        quad_tree.GetPreferabilityCostForNode(BLNode), bl_unique_ids_blocking));
                    break;
                case NAV_QUAD_TREE_NAVIGABLE_NODE:
                    SetBLNode(new CNavNavigableLeafNode(blpos, QuadTreeLevel + 1, NavLayer,
                        quad_tree.GetPreferabilityCostForNode(BLNode)));
                    break;
                }
            }
            ENavQuadTreeNodeType br_type = NAV_QUAD_TREE_NON_LEAF_NODE;
            std::vector<unsigned __int64> br_unique_ids_blocking;
            {
                C2DVector brpos(Position.X + quarter_size, Position.Y + quarter_size);
                BRNode = new CNavQuadTreeNode(brpos, QuadTreeLevel + 1, NavLayer, quad_tree, br_type, br_unique_ids_blocking);
                switch (br_type) {
                case NAV_QUAD_TREE_BLOCKED_NODE:
                    SetBRNode(quad_tree.GetBlockedNode());
                    break;
                case NAV_QUAD_TREE_SWITCHABLE_NODE:
                    SetBRNode(new CNavSwitchableLeafNode(brpos, QuadTreeLevel + 1, NavLayer,
                        quad_tree.GetPreferabilityCostForNode(BRNode), br_unique_ids_blocking));
                    break;
                case NAV_QUAD_TREE_NAVIGABLE_NODE:
                    SetBRNode(new CNavNavigableLeafNode(brpos, QuadTreeLevel + 1, NavLayer,
                        quad_tree.GetPreferabilityCostForNode(BRNode)));
                    break;
                }
            }
            if (tl_type == NAV_QUAD_TREE_BLOCKED_NODE && tr_type == NAV_QUAD_TREE_BLOCKED_NODE &&
                bl_type == NAV_QUAD_TREE_BLOCKED_NODE && br_type == NAV_QUAD_TREE_BLOCKED_NODE)
                type_node_should_be = NAV_QUAD_TREE_BLOCKED_NODE;
        } else if (blockage_is_switchable) {
            type_node_should_be = NAV_QUAD_TREE_SWITCHABLE_NODE;
        } else {
            type_node_should_be = NAV_QUAD_TREE_BLOCKED_NODE;
        }
    }
}