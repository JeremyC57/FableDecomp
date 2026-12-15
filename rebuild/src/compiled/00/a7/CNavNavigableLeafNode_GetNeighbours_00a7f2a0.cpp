// CNavNavigableLeafNode::GetNeighbours() -- the leaf's neighbour vector (its Neighbours member at +0x14)
// Leaf: ?GetNeighbours@CNavNavigableLeafNode@@UAEPAV?$CSmallVector@PBVCANavQuadTreeNode@@$07@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A7F2A0, 4 bytes (`lea eax,[ecx+14h] ; ret`). Vtable 0x0129DDA4 slot 1 (the non-const overload; the
//   overloads sit in reverse order, slot 2 is the const one at 0x00A7F290). Placed with the class-body inlines after the module's .cpp
//   bodies (0x00A7F290 / 0x00A7F2A0 / 0x00A7F2B0), as retail emits a COMDAT from the vtable.
// Name: FableWin.pdb ?GetNeighbours@CNavNavigableLeafNode@@UAEPAV?$CSmallVector@PBVCANavQuadTreeNode@@$07@@XZ (one PDB name set: FableWin;
//   Ego_r carries only the const overload). Was the free stand-in ?M@C_00a7f2a0@@QAEPAXXZ (advisor kit r11).
// Form (GOTCHAS nf86 / nf88): the body is the class-body inline of engine/CNavNavigableLeafNode.h (NAV_BUILD_LEAF_VTABLE_PASS30), which every
//   TU that emits the vftable also emits pick-any; the scaffolding helper below makes this object emit it the same way.
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_NAV_BUILD_LEAF_VTABLE_PASS30
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#include "engine/CNavNavigableLeafNode.h"

namespace {
// Fidelity: scaffolding, not retail: one non-virtual (qualified) call of the header's inline override, so this object emits it as a pick-any
// COMDAT and nothing else (taking its address would give a vcall thunk; constructing the class would emit the whole vftable). Unreferenced
// and internal to this TU.
CSmallVector<const CANavQuadTreeNode*, 8>* ReferenceGetNeighbours(CNavNavigableLeafNode& node)
{
    return node.CNavNavigableLeafNode::GetNeighbours();
}
}
