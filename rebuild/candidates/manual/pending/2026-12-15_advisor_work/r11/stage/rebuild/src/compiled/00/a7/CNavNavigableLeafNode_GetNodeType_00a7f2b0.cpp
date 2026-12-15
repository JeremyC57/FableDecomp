// CNavNavigableLeafNode::GetNodeType() const -- a navigable leaf: NAV_NODE_NAVIGABLE (1)
// Leaf: ?GetNodeType@CNavNavigableLeafNode@@UBE?AW4ENavQuadTreeNodeType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A7F2B0, 6 bytes (`mov eax,1 ; ret`). Vtable 0x0129DDA4 slot 6 (+0x18).
// Name: FableWin.pdb ?GetNodeType@CNavNavigableLeafNode@@UBE?AW4ENavQuadTreeNodeType@@XZ (one PDB name set: FableWin). Was the free __fastcall
//   stand-in ?CNavNavigableLeafNode_GetNodeType@@YIHXZ (advisor kit r11). The header declares it out of line (NAVQUADTREE_BUILD_PASS30).
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_NAV_BUILD_LEAF_VTABLE_PASS30
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#include "engine/CNavNavigableLeafNode.h"

ENavQuadTreeNodeType CNavNavigableLeafNode::GetNodeType() const
{
    return NAV_NODE_NAVIGABLE;
}
