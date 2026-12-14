// Flags: /O2 /Oy /W3
// Leaf: ?RemoveRegionZero@CNavQuadTreeNode@@MAE_NXZ
#define FABLE_RETAIL_CANAVQUADTREENODE_FRIENDNODE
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

bool CNavQuadTreeNode::RemoveRegionZero()
{
    if (TLNode->LeafNode) {
        if (TLNode->GetRegionID() == 0 && TLNode->GetNodeType() == NAV_QUAD_TREE_NAVIGABLE_NODE)
            SetTLNode(CNavQuadTree::GetBlockedNode());
    } else if (TLNode->RemoveRegionZero()) {
        if (TLNode != CNavQuadTree::GetBlockedNode())
            delete TLNode;
        TLNode = CNavQuadTree::GetBlockedNode();
    }
    if (TRNode->LeafNode) {
        if (TRNode->GetRegionID() == 0 && TRNode->GetNodeType() == NAV_QUAD_TREE_NAVIGABLE_NODE)
            SetTRNode(CNavQuadTree::GetBlockedNode());
    } else if (TRNode->RemoveRegionZero()) {
        if (TRNode != CNavQuadTree::GetBlockedNode())
            delete TRNode;
        TRNode = CNavQuadTree::GetBlockedNode();
    }
    if (BLNode->LeafNode) {
        if (BLNode->GetRegionID() == 0 && BLNode->GetNodeType() == NAV_QUAD_TREE_NAVIGABLE_NODE)
            SetBLNode(CNavQuadTree::GetBlockedNode());
    } else if (BLNode->RemoveRegionZero()) {
        if (BLNode != CNavQuadTree::GetBlockedNode())
            delete BLNode;
        BLNode = CNavQuadTree::GetBlockedNode();
    }
    if (BRNode->LeafNode) {
        if (BRNode->GetRegionID() == 0 && BRNode->GetNodeType() == NAV_QUAD_TREE_NAVIGABLE_NODE)
            SetBRNode(CNavQuadTree::GetBlockedNode());
    } else if (BRNode->RemoveRegionZero()) {
        if (BRNode != CNavQuadTree::GetBlockedNode())
            delete BRNode;
        BRNode = CNavQuadTree::GetBlockedNode();
    }
    if (TLNode->GetNodeType() == NAV_QUAD_TREE_BLOCKED_NODE && TRNode->GetNodeType() == NAV_QUAD_TREE_BLOCKED_NODE && BRNode->GetNodeType() == NAV_QUAD_TREE_BLOCKED_NODE && BLNode->GetNodeType() == NAV_QUAD_TREE_BLOCKED_NODE)
        return true;
    return false;
}
