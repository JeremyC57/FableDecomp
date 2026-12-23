// std::vector<CNavQuadTree::CNavigationLayer>::_M_fill_insert(iterator pos, size_type n, const value_type& x) -- STLport fill insert of n copies of one navigation layer: in place through a local copy of x when the spare capacity holds n (shift the tail, then fill), else hand over to _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@VCNavigationLayer@CNavQuadTree@@V?$allocator@VCNavigationLayer@CNavQuadTree@@@std@@@std@@QAEXPAVCNavigationLayer@CNavQuadTree@@IABV34@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A85CC0, 342 bytes, thiscall `ret 0Ch`.
// Identity (proven): the landed vector<CNavQuadTree::CNavigationLayer>::resize 0x00A85EC0 calls it; its overflow branch is
//   this vector's _M_insert_overflow 0x00A85B90. The landed resize binds it as a protected member; STLport 4.6 declares
//   _M_fill_insert public (NOTES.md, Review at landing).
// Callees: the three member vector copy constructors 0x00A80B80 / 0x00A83170 / 0x00A83A30 (the local x copy, inline
//   implicit CNavigationLayer copy) and CNavigationLayer's out-of-line implicit destructor 0x00A851E0;
//   __uninitialized_copy 0x00A85420, __copy_backward 0x00A85740 (reached through the inline __copy_backward_ptrs with the
//   random-access tag and the null distance pointer), fill 0x00A85810, __uninitialized_fill_n 0x00A85560,
//   _M_insert_overflow 0x00A85B90.
// Shape: STLport 4.6 vector.c `_M_fill_insert` verbatim (no EH); the tag-taking helpers are same-TU noinline stand-ins
//   that never read their tags, so the tags are homed on argument slots as in retail.
// Layout: engine/CNavQuadTree.h has no nested CNavigationLayer; it is included under a layout name and CNavQuadTree is
//   re-derived from it to carry the nested class (the donor pattern).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_NAV_AREA_INITIALISE_PASS30
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREE
#include "engine/CNavQuadTree.h"

template void std::vector<CNavQuadTree::CNavigationLayer>::_M_fill_insert(CNavQuadTree::CNavigationLayer*, unsigned int, const CNavQuadTree::CNavigationLayer&);
