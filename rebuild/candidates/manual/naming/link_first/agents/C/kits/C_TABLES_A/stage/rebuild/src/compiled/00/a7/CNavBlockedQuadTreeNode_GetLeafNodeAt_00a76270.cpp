// CNavBlockedQuadTreeNode::GetLeafNodeAt(const C2DVector&) const -- a blocked node is its own leaf at every position.
// Leaf: ?GetLeafNodeAt@CNavBlockedQuadTreeNode@@MBEPBVCANavQuadTreeNode@@ABVC2DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A76270, 5 bytes; slot 11 of the table 0x0129DD3C. Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_VT_CNAVBLOCKEDQUADTREENODE
#include "engine/CNavBlockedQuadTreeNode.h"

const CANavQuadTreeNode* CNavBlockedQuadTreeNode::GetLeafNodeAt(const C2DVector&) const
{
    return this;
}
