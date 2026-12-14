// std::__destroy_aux(CNavigationLayer* first, CNavigationLayer* last, const __false_type&) -- destroy a range of 40-byte navigation layers: per layer free the switchable line-list map, the line lists and the node array
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A85930, 108 bytes, /Gr `__fastcall` (first ecx -> esi, last edx -> edi, the
//   tag reference on the stack), `ret 4`.
// Identity: 12 call sites in the navigation quad-tree TU: the CNavQuadTree destructor 0x00A7A7F0, Initialise 0x00A7A8D0,
//   LoadFromFile 0x00A7AF60 and the vector<CNavQuadTree::CNavigationLayer> erase/assign/insert bodies 0x00A859A0..0x00A85F07
//   (`_Destroy(first, last)` of the 40-byte layer). The catalog's "_Copy_impl<CNavigationPosition*, ...>" is propagated.
// Layout: Ego_r CNavQuadTree::CNavigationLayer with retail STLport containers (see the landed ClearNodes 0x00A792E0):
//   CArray<CANavQuadTreeNode*> Nodes +0x00, vector<list<C2DLineF> > LineLists +0x0C, CVectorMap<unsigned __int64,
//   list<C2DLineF> > SwitchableLineLists +0x18 (vector +0x18, Compare +0x24, Dirty +0x25) = 0x28 bytes.
// Callees: __destroy_aux over the map's (key, list) pairs 0x00A83420 and over the line lists 0x00A827D0 (both
//   `__fastcall`, the same frame-byte tag), free 0x00BFEA14. Retry pass 3: both callees get same-TU noinline stand-in
//   bodies that never read the tag; VC7.1 then packs both tag temporaries into one frame byte ([esp+0Bh]) as retail.
// Shape: STLport `for (; first != last; ++first) _Destroy(&*first);` with the layer's implicit destructor inline: members
//   in reverse order, each ~vector = `_Destroy(start, finish)` (an out-of-line __destroy_aux for the two non-trivial
//   element types, nothing for the node pointers) then `_Vector_base` deallocation (`if (start) free(start)`, start
//   re-read after the call). The two out-of-line instantiations are declared as explicit specialisations.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Same-TU stand-ins for the two out-of-line instances (never read the tag), so VC7.1 packs both tag temporaries
//   into one frame byte as retail does.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a85930 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__destroy_aux@PAVCNavigationLayer@CNavQuadTree@@@std@@YIXPAVCNavigationLayer@CNavQuadTree@@0ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_NAV_AREA_INITIALISE_PASS30
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "engine/CNavQuadTree.h"
typedef CNavQuadTree::CNavigationLayer Layer;
namespace std {
template void FABLE_FASTCALL __destroy_aux(Layer*, Layer*, const __false_type&);
}
