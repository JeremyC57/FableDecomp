// CNavQuadTreeNode::CNavQuadTreeNode(const C2DVector&, unsigned char, unsigned char, const CNavQuadTree&, ENavQuadTreeNodeType&, vector<unsigned __int64>&) -- build an inner quad-tree node with no children yet and let Initialise subdivide it
// Leaf: ??0CNavQuadTreeNode@@QAE@ABVC2DVector@@EEABVCNavQuadTree@@AAW4ENavQuadTreeNodeType@@AAV?$vector@_KV?$allocator@_K@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A7A570, 98 bytes (+ int3 padding; `ret 18h`).
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable() @ 0x0099A2F0 (out of line, vtable 0x0129A7C4), CNavQuadTreeNode::Initialise(const CNavQuadTree&,
//   ENavQuadTreeNodeType&, vector<unsigned __int64>&) @ 0x00A79B30. Vtables: CANavQuadTreeNode 0x0129CBBC, CNavQuadTreeNode 0x0129DCD4.
// Names: Ego_r.pdb / FableWin.pdb ??0CNavQuadTreeNode@@QAE@ABVC2DVector@@EEABVCNavQuadTree@@AAW4ENavQuadTreeNodeType@@AAV?$vector@_KV?$allocator@_K@std@@@std@@@Z
//   and ?Initialise@CNavQuadTreeNode@@IAEXABVCNavQuadTree@@AAW4ENavQuadTreeNodeType@@AAV?$vector@_KV?$allocator@_K@std@@@std@@@Z (STLport's
//   std::vector is a class: `V?$vector@_KV?$allocator`).
// Shape: the inline CANavQuadTreeNode ctor (its vtable store, the position through C2DVector's memberwise copy ctor, level,
//   layer, LeafNode = true, Blocked = false) merges with the derived initialisers (four null children); every store lands before
//   the derived vtable store, then the call to Initialise.
// Header port (wfm4 NAVQT, 2026-12-02; F-M2P2-1): the row-local C2DVector / CBaseClassNonCopyable / CANavQuadTreeNode /
//   CNavQuadTreeNode / `struct vector` models are gone. The constructor is the engine header's inline one (engine/CNavQuadTreeNode.h
//   under FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30, the form CNavQuadTreeNode::Initialise 0x00A79B30 expands at its four child sites),
//   so this object emits it as a pick-any COMDAT like every includer (GOTCHAS nf86 / nf88).
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_CNAVQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREENODE_GETLEAF_PASS26
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CNAVQUADTREENODE_RTTI_DECLS
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_GENERATOR_CTOR
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_STLP_VECTOR
#include <new>
#include "engine/CNavQuadTreeNode.h"

namespace {
// Fidelity: scaffolding, not retail (GOTCHAS nf86 / nf88; the 0x004538EB form): a placement construction through the header's inline
//   constructor, so this object emits the constructor out of line as a pick-any COMDAT. Internal to this TU (hashed name); never called.
void ReferenceNavQuadTreeNodeCtor(void* where, const C2DVector& pos, const CNavQuadTree& quad_tree, ENavQuadTreeNodeType& type_node_should_be,
                                  std::vector<unsigned __int64>& unique_ids_blocking)
{
    new (where) CNavQuadTreeNode(pos, 0, 0, quad_tree, type_node_should_be, unique_ids_blocking);
}
}
