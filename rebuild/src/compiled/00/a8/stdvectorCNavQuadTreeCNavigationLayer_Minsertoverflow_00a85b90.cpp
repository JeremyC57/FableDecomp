// std::vector<CNavQuadTree::CNavigationLayer>::_M_insert_overflow(pointer position, const value_type& x, const __false_type&, size_type fill_len, bool atend) -- STLport growth insert of 40-byte navigation layers: allocate size + max(size, fill_len), copy the head, x once (inline layer copy) or fill_len times, the tail unless atend, destroy and free the old block, adopt the new one
// Leaf: ?_M_insert_overflow@?$vector@VCNavigationLayer@CNavQuadTree@@V?$allocator@VCNavigationLayer@CNavQuadTree@@@std@@@std@@IAEXPAVCNavigationLayer@CNavQuadTree@@ABV34@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A85B90, 289 bytes, thiscall `ret 14h` (five arguments).
// Identity (proven): the landed push_back 0x00A85E40 of CNavQuadTree::NavigationLayers (vector<CNavQuadTree::CNavigationLayer>,
//   Ego_r.pdb) and this vector's _M_fill_insert 0x00A85CC0 call it; the element copy is CNavigationLayer's implicit copy
//   constructor (member order of the landed CNavigationLayer::operator= 0x00A85700). The landed push_back binds it with a
//   public member; STLport 4.6 declares _M_insert_overflow protected (NOTES.md, Review at landing).
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14; __uninitialized_copy 0x00A85420 (head and tail), __uninitialized_fill_n
//   0x00A85560 (this chunk), __destroy_aux 0x00A85930 (the inline _M_clear); for the single x the three member vector
//   copy constructors 0x00A80B80 (vector<CANavQuadTreeNode*>), 0x00A83170 (vector<list<C2DLineF> >), 0x00A83A30
//   (vector<pair<unsigned __int64, list<C2DLineF> > >) and the Dirty byte.
// Shape: STLport 4.6 vector.c verbatim (no EH), the 0x00A75010 model with _M_clear inline; the copy helpers are the
//   bodies of the shared header, out of line; they never read their tags, so the tags are homed on the atend slot as in retail.
// Layout: engine/CNavQuadTree.h (FABLE_RETAIL_CNAVQUADTREE) holds the nested CNavigationLayer.
// Flags: /O2 /Oy /W3 /Gr
// Port (wrong-copies work, 2026-12-28): the local STLport model is gone; the shared headers supply the vector, its helpers and the element, so the helper copies are the retail ones.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CNAVQUADTREE
#include "engine/CNavQuadTree.h"
typedef CNavQuadTree::CNavigationLayer Layer;
template void std::vector<Layer>::_M_insert_overflow(Layer*, const Layer&, const std::__false_type&, unsigned int, bool);
