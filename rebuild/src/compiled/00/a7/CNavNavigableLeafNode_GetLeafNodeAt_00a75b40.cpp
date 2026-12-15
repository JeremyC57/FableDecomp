// CNavNavigableLeafNode::GetLeafNodeAt(const C2DVector&) const -- a leaf is its own leaf at every position: returns this
// Leaf: ?GetLeafNodeAt@CNavNavigableLeafNode@@MBEPBVCANavQuadTreeNode@@ABVC2DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A75B40, 5 bytes (`mov eax,ecx ; ret 4`). Vtable 0x0129DDA4 slot 11 (protected).
// Name: Ego_r.pdb and FableWin.pdb ?GetLeafNodeAt@CNavNavigableLeafNode@@MBEPBVCANavQuadTreeNode@@ABVC2DVector@@@Z. Was the free __fastcall
//   stand-in ?CNavNavigableLeafNode_GetLeafNodeAt@@YIPAXPAXHH@Z (advisor kit r11). The header declares it (NAVQUADTREE_BUILD_PASS30).
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_NAV_BUILD_LEAF_VTABLE_PASS30
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#include "engine/CNavNavigableLeafNode.h"

const CANavQuadTreeNode* CNavNavigableLeafNode::GetLeafNodeAt(const C2DVector&) const
{
    return this;
}
