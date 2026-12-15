// CNavNavigableLeafNode::GetPreferabilityCost() const -- the leaf's preferability cost byte (+0x1C)
// Leaf: ?GetPreferabilityCost@CNavNavigableLeafNode@@UBEEXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A75A90, 4 bytes (`mov al,[ecx+1Ch] ; ret`). Vtable 0x0129DDA4 slot 8. Name: Ego_r.pdb and FableWin.pdb.
// Owner port (advisor kit r13, nav family N2; RULINGS Q5): the header defines this override in the class body (NAV_BUILD_LEAF_VTABLE_PASS30),
//   so every TU that emits the vftable (0x00A7A8D0, the generator constructors) emits it pick-any. This row defined it strongly out of line
//   (RTTI_DECLS), which gave LNK2005 against them. It now uses the same inline body in the nf86 / nf88 form: the scaffolding helper below makes
//   this object emit it as a pick-any COMDAT too. Bytes unchanged.
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_NAV_BUILD_LEAF_VTABLE_PASS30
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#include "engine/CNavNavigableLeafNode.h"

namespace {
// Fidelity: scaffolding, not retail: one non-virtual (qualified) call of the header's inline override, so this object emits it as a pick-any
// COMDAT and nothing else. Unreferenced and internal to this TU.
unsigned char ReferenceGetPreferabilityCost(const CNavNavigableLeafNode& node)
{
    return node.CNavNavigableLeafNode::GetPreferabilityCost();
}
}
