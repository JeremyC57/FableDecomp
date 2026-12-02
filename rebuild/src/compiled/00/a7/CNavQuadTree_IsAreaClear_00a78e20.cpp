// CNavQuadTree::IsAreaClear(const CANavQuadTreeNode* node, bool& switchable, vector<unsigned __int64>& ids) const -- whether a candidate node's square is free of obstacles: no 255 topology weight under it (layer 0), no navigation line of the cells it covers, and no switchable line list; a switchable list that blocks it sets `switchable` and records its id
// Leaf: ?IsAreaClear@CNavQuadTree@@QBE_NPBVCANavQuadTreeNode@@AA_NAAV?$vector@_KV?$allocator@_K@std@@@std@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A78E20, 1042 bytes, thiscall `ret 0Ch`, ebp frame (the inline-asm floor helper).
// Identity: Ego_r.pdb ?IsAreaClear@CNavQuadTree@@QBE_NPBVCANavQuadTreeNode@@AA_NAAV?$vector@_KV?$allocator@_K@std@@@std@@@Z
//   (donor 0x00BBDF70, between AddToIndexTable and CNavRegion::AddConnectionToConnectionList): `this` is the tree (+7 MapPos,
//   +0x10 MapWidth, +0x1C NavigationLayers, +0x34 TopologyWeights), the bool& is cleared first (`mov byte ptr [eax],0`), the
//   u64 ids are pushed on a switchable hit, and the caller CNavQuadTreeNode::Initialise 0x00A79B30 tests the bool result
//   (0x00A79B7C). Label correction: the manifest's `_global::CNavQuadTree_InitializeLeafNode` is propagated.
// Callees: __ftol2 0x00BFEA70, CNavQuadTree::IsAreaBlockedByLines 0x00A76F30 (same TU; body above), the STLport growth paths
//   vector<const list<C2DLineF>*>::_M_insert_overflow 0x00A81590 and vector<unsigned __int64>::_M_insert_overflow 0x00617370,
//   free 0x00BFEA14 (the local vectors' storage). Data: g_QuadTreeLevelSizes 0x0129DCAC, 0.5f, 0.125f (the /8 cell size),
//   2^32 (the unsigned-to-float fix-up).
// Shape: the node's square is the inline GetAreaCovering; the topology scan converts with __ftol2; the cell range of the
//   line lists is GFFloatToLongFloor (the engine's asm floor, engine/GFFloatToLongFloor.h) of the four edges divided by 8,
//   widened to at least one cell, walked with unsigned counters (`jae`, the 2^32 fix-up). VC7.1 keeps the growth paths
//   out of line only when they are same-TU bodies under auto_inline(off) (the header's out-of-class templates are expanded
//   otherwise, 1238 bytes), and keeps the push_back finish pointer in esi only when IsAreaBlockedByLines is a same-TU body
//   (it then knows the vector does not escape; 1043v1042 without it).
// Retail-asm: 0x00A78F80 `fistp dword ptr [ebp-14h]` / 0x00A78FC8 / 0x00A79010 / 0x00A7905E (each with its `fild ; fadd ; fstp ;
//   mov eax ; cmp eax ; jne ; inc dword ptr`): the engine's GFFloatToLongFloor inline-asm block, expanded four times; this row
//   calls the shared helper (engine/GFFloatToLongFloor.h) and has no asm of its own.
// Owner port (wfm4 NAVQT, 2026-12-02): retail compiles IsAreaClear, IsAreaBlockedByLines, the two growth paths and
//   CNavQuadTreeNode::Initialise 0x00A79B30 in one TU; the shared engine/CNavQuadTreeBuild.inl carries those same-TU bodies (inline
//   under auto_inline(off), so each stays a call, as retail) for every row of that TU. This row's former copies of the bodies (a
//   strong IsAreaBlockedByLines beside its owner 0x00A76F30, strong growth paths, a strong self) are gone: the object now emits all
//   of them as pick-any COMDATs like the Initialise row (GOTCHAS nf86 / nf88), so the two rows link side by side. The level table
//   reads under the landed g_QuadTreeLevelSizes spelling (FABLE_RETAIL_NAVQUADTREE_BUILD_LANDED_LEVEL_SIZES, ruling R-WFM4-3).
// Headers: engine/CNavQuadTree.h FABLE_RETAIL_CNAVQUADTREE, engine/CANavQuadTreeNode.h FABLE_RETAIL_CANAVQUADTREENODE (GetSize /
//   GetAreaCovering), engine/CNavQuadTreeBuild.inl FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30, engine/C2DLineF.h, engine/GFFloatToLongFloor.h.
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_NAVQUADTREE_BUILD_LANDED_LEVEL_SIZES
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREE
#include "engine/CNavQuadTree.h"
#include "engine/CNavQuadTreeBuild.inl"

namespace {
// Fidelity: scaffolding, not retail (GOTCHAS nf86 / nf88; the 0x0041C7A0 form): takes the address of the shared same-TU body so this
//   object emits it as a pick-any COMDAT. Internal to this TU (hashed name); nothing calls it.
bool (CNavQuadTree::*ReferenceIsAreaClear())(const CANavQuadTreeNode*, bool&, std::vector<unsigned __int64>&) const
{
    return &CNavQuadTree::IsAreaClear;
}
}
