// CNavNavigableLeafNode::SetUpNeighboursWithLeaf(ENavQuadTreeNeighbours, CANavQuadTreeNode*) -- when the other leaf is navigable or switchable, make the two leaves neighbours of each other
// Leaf: ?SetUpNeighboursWithLeaf@CNavNavigableLeafNode@@MAEXW4ENavQuadTreeNeighbours@@PAVCANavQuadTreeNode@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A76B90, 121 bytes (+ int3 padding; `ret 8`). Vtable 0x0129DDA4 slot 16.
// Callees: the leaf's virtual slots 6 GetNodeType (+0x18; 1 = navigable, 3 = switchable) and 1 GetNeighbours (+4),
//   CSmallVector<const CANavQuadTreeNode*, 8>::resize(long, const T&) @ 0x00A7DB10.
// Shape: the inline push_back `resize(size() + 1)` + `data[size - 1] = value`, its default `T()` fill homed in the unused first
//   argument's slot; the leaf's vector first (it receives `this`), then our own.
// Name: Ego_r.pdb and FableWin.pdb ?SetUpNeighboursWithLeaf@CNavNavigableLeafNode@@MAEXW4ENavQuadTreeNeighbours@@PAVCANavQuadTreeNode@@@Z
//   (protected, the neighbour-side enum). Was ?SetUpNeighboursWithLeaf@CNavNavigableLeafNode@@UAEXJPAVCANavQuadTreeNode@@@Z on a row-local
//   CANavQuadTreeNode / CNavNavigableLeafNode / std::list / CSmallVector model (advisor kit r12: ported onto the shared headers).
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_NAV_BUILD_LEAF_VTABLE_PASS30
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE
#include "engine/CNavNavigableLeafNode.h"

void CNavNavigableLeafNode::SetUpNeighboursWithLeaf(ENavQuadTreeNeighbours, CANavQuadTreeNode* leaf)
{
    if (leaf->GetNodeType() == NAV_NODE_NAVIGABLE || leaf->GetNodeType() == NAV_NODE_SWITCHABLE) {
        leaf->GetNeighbours()->push_back(this);
        Neighbours.push_back(leaf);
    }
}
