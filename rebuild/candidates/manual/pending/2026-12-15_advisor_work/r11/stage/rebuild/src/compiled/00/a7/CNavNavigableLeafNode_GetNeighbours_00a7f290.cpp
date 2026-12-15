// CNavNavigableLeafNode::GetNeighbours() const -- the leaf's neighbour vector (its Neighbours member at +0x14), read-only
// Leaf: ?GetNeighbours@CNavNavigableLeafNode@@UBEPBV?$CSmallVector@PBVCANavQuadTreeNode@@$07@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A7F290, 4 bytes (`lea eax,[ecx+14h] ; ret`). Vtable 0x0129DDA4 slot 2 (the const overload; slot 1 is the
//   non-const one at 0x00A7F2A0). With the class-body inlines after the module's .cpp bodies.
// Name: Ego_r.pdb and FableWin.pdb ?GetNeighbours@CNavNavigableLeafNode@@UBEPBV?$CSmallVector@PBVCANavQuadTreeNode@@$07@@XZ. Was the free
//   stand-in ?M@C_00a7f290@@QAEPAXXZ (advisor kit r11).
// Form (GOTCHAS nf86 / nf88): the class-body inline of engine/CNavNavigableLeafNode.h (NAV_BUILD_LEAF_VTABLE_PASS30), emitted pick-any here by
//   the scaffolding helper below, as by every TU that emits the vftable.
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_NAV_BUILD_LEAF_VTABLE_PASS30
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#include "engine/CNavNavigableLeafNode.h"

namespace {
// Fidelity: scaffolding, not retail: one non-virtual (qualified) call of the header's inline override, so this object emits it as a pick-any
// COMDAT and nothing else (taking its address would give a vcall thunk; constructing the class would emit the whole vftable). Unreferenced
// and internal to this TU.
const CSmallVector<const CANavQuadTreeNode*, 8>* ReferenceGetNeighbours(const CNavNavigableLeafNode& node)
{
    return node.CNavNavigableLeafNode::GetNeighbours();
}
}
