// std::__uninitialized_fill_n(CNavQuadTree::CNavigationLayer* first, unsigned int n, const CNavQuadTree::CNavigationLayer& x, const __false_type&) -- placement copy-construct n copies of one navigation layer (node-pointer array, line lists, switchable line-list map) into raw storage, return the end
// Leaf: ??$__uninitialized_fill_n@PAVCNavigationLayer@CNavQuadTree@@IV12@@std@@YIPAVCNavigationLayer@CNavQuadTree@@PAV12@IABV12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A85560, 308 bytes, /Gr `__fastcall` (first ecx, n edx; x and the tag reference on
//   the stack), `ret 8`.
// Identity (proven): its callers are vector<CNavQuadTree::CNavigationLayer>'s _M_insert_overflow 0x00A85B90 and
//   _M_fill_insert 0x00A85CC0 (both bound to that vector by landed callers), and the 0x28-byte element copy is
//   CNavigationLayer's implicit copy constructor -- the member order of the landed CNavigationLayer::operator= 0x00A85700:
//   Nodes (CArray<CANavQuadTreeNode*>) +0x0, LineLists (vector<list<C2DLineF> >) +0xC, SwitchableLineLists
//   (CVectorMap<unsigned __int64, list<C2DLineF>, ...>: Data +0x18, empty Compare +0x24, Dirty +0x25).
// Callees: malloc 0x00BFEA0E (each vector's _Vector_base(n)), memmove 0x00BFEAE6 (the pointer array's __copy_trivial),
//   the landed list<C2DLineF> __uninitialized_copy 0x00A82730 and pair<unsigned __int64, list<C2DLineF> >
//   __uninitialized_copy 0x00A83340 (__fastcall, tag on the stack).
// Shape: STLport 4.6 `for (; n > 0; --n, ++cur) _Construct(&*cur, x);` (unsigned n: `jbe`), placement-new null test,
//   the three STLport vector copy constructors inline (zeroed base, allocate(x.size()), then the POD memmove or the
//   out-of-line element copy).
// Layout: engine/CNavQuadTree.h (FABLE_RETAIL_CNAVQUADTREE) holds the nested CNavigationLayer.
// Port (wrong-copies work, 2026-12-28): the local STLport model is gone; the shared headers supply the vector, its helpers and the element, so the helper copies are the retail ones.
// Flags: /Gr
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CNAVQUADTREE
#include "engine/CNavQuadTree.h"
typedef CNavQuadTree::CNavigationLayer Layer;
template Layer* __fastcall std::__uninitialized_fill_n(Layer*, unsigned int, const Layer&, const std::__false_type&);
