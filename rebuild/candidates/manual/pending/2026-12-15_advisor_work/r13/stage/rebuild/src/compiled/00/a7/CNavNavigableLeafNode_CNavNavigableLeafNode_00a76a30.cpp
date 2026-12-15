// CNavNavigableLeafNode::CNavNavigableLeafNode(const C2DVector& position, unsigned char level, unsigned char layer, unsigned char preferability) -- a navigable leaf: the quad-tree node fields, not blocked, no region, no neighbours yet, the preferability cost
// Leaf: ??0CNavNavigableLeafNode@@QAE@ABVC2DVector@@EEE@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A76A30, 80 bytes, `ret 10h`. Name: Ego_r.pdb ??0CNavNavigableLeafNode@@QAE@ABVC2DVector@@EEE@Z;
//   the catalog label agrees. Vtables 0x0129CBBC CANavQuadTreeNode, 0x0129DDA4 CNavNavigableLeafNode (rtti-vtables.tsv).
// Layout: Ego_r.pdb CANavQuadTreeNode {CBaseClassNonCopyable vptr, Position +4, QuadTreeLevel +0xC, NavLayer +0xD, LeafNode
//   +0xE, Blocked +0xF}; CNavNavigableLeafNode PRegion +0x10, Neighbours (CSmallVector {Start, schar Size}) +0x14,
//   PreferabilityCost +0x1C. Callee: CBaseClassNonCopyable::CBaseClassNonCopyable() 0x0099A2F0.
// Shape: the CANavQuadTreeNode constructor body sets LeafNode = true / Blocked = false (both land before the derived vtable
//   store, as PRegion's init does); a memberwise user copy constructor on C2DVector keeps the Y store ahead of the level
//   store; the CSmallVector member's inline constructor zeroes Start and Size after the vtable.
// Owner port (advisor kit r13, nav family N2; RULINGS Q5): retail's out-of-line copy of the header's inline generator constructor
//   (FABLE_RETAIL_CNAVNAVIGABLELEAFNODE_GENERATOR_CTOR / CANAVQUADTREENODE_GENERATOR_CTOR, Ego_r ??0CNavNavigableLeafNode@@QAE@ABVC2DVector@@EEE@Z),
//   which 0x00A7A8D0 and the generator CNavSwitchableLeafNode constructor 0x00A79930 emit pick-any. This row defined it strongly on a row-local
//   model (LNK2005 against them); it now uses the header body in the nf86 / nf88 form, and the scaffolding helper below makes this object emit it
//   as a pick-any COMDAT. Constructing the class also emits the vftables and their inline slots pick-any, as every generator TU does.
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_NAV_BUILD_LEAF_VTABLE_PASS30
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CANAVQUADTREENODE_GENERATOR_CTOR
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE_GENERATOR_CTOR
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE_REGION
#define FABLE_RETAIL_NAV_LEAF_DTOR_PASS33
#include "engine/CNavNavigableLeafNode.h"

namespace {
// Fidelity: scaffolding, not retail: the smallest use of the header's inline generator constructor, so this object emits it as a pick-any COMDAT
// (with the class's vftable, as the q11120 pattern of 0x00B9C110). Unreferenced and internal to this TU.
void ReferenceNavigableLeafNodeConstructor(const C2DVector& position)
{
    CNavNavigableLeafNode node(position, 0, 0, 0);
}
}
