// std::vector<CNavQuadTree::CNavigationLayer>::push_back(const CNavQuadTree::CNavigationLayer& x) -- append a copy of a 40-byte navigation layer (node array, line lists, switchable line-list map) to the quad tree's layer array
// Leaf: ?push_back@?$vector@VCNavigationLayer@CNavQuadTree@@V?$allocator@VCNavigationLayer@CNavQuadTree@@@std@@@std@@QAEXABVCNavigationLayer@CNavQuadTree@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A85E40, 105 bytes, thiscall `ret 4`.
// Identity: the only call site 0x00A7AA36 is CNavQuadTree::Initialise 0x00A7A8D0 (NavigationLayers +0x1C); the overflow
//   0x00A85B90 is this vector's _M_insert_overflow (it calls the layer __destroy_aux 0x00A85930). The catalog's
//   "Vector_AssignCopy_NavQuadLayer" is descriptive.
// Callees: the out-of-line STLport copy constructors of vector<CANavQuadTreeNode*> 0x00A80B80, vector<list<C2DLineF> >
//   0x00A83170 and vector<pair<unsigned __int64, list<C2DLineF> > > 0x00A83A30; _M_insert_overflow(pos, x, tag, 1, true)
//   0x00A85B90.
// Layout: CNavigationLayer (0x28) = Nodes +0x00, LineLists +0x0C, SwitchableLineLists +0x18 (CVectorMap: vector +0x18,
//   Compare +0x24, Dirty +0x25), as in the layer __destroy_aux 0x00A85930 (engine/CNavQuadTree.h, FABLE_RETAIL_CNAVQUADTREE).
// Shape: STLport push_back inline: `_Construct(_M_finish, x)` = the layer's implicit copy constructor under the
//   placement-new null test (three vector copy calls, nothing for the empty comparator, the Dirty byte through cl),
//   then `++_M_finish` re-read after the calls; the full arm passes the empty tag homed in the dead `x` slot.
// wfr3 C10 (2026-12-02): moved off the row-local one-parameter std::list / std::vector / CArray / CVectorMap / CNavQuadTree models (the
//   LineLists copy bound the abbreviated ??0?$vector@V?$list@VC2DLineF@@@std@@..., the map copy ??0?$vector@V?$pair@_KV?$list@VC2DLineF@@@std@@...)
//   onto engine/CNavQuadTree.h, engine/CArray.h, engine/CVectorMap.h and stlport/fable_containers.h: the copy constructor and
//   _M_insert_overflow are declaration-only (FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY, FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY), so the
//   calls bind the STLport spellings with their allocators; explicit instantiation of the header's push_back.
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CNAVQUADTREE
#include "stlport/fable_containers.h"
#include "engine/CArray.h"
#include "engine/CVectorMap.h"
#include "engine/CNavQuadTree.h"

template void std::vector<CNavQuadTree::CNavigationLayer>::push_back(const CNavQuadTree::CNavigationLayer& __x);
