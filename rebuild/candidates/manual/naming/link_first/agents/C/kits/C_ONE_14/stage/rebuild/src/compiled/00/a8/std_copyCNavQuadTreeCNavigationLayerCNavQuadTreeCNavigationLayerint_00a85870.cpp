// std::__copy(CNavQuadTree::CNavigationLayer* first, CNavQuadTree::CNavigationLayer* last, CNavQuadTree::CNavigationLayer* result, std::random_access_iterator_tag const&, int*) -- STLport 4.6 _algobase.h: random-access counted forward copy `for (n = last - first; n > 0; --n) *result++ = *first++`, return the advanced result
// Leaf: ??$__copy@PAVCNavigationLayer@CNavQuadTree@@PAV12@H@std@@YIPAVCNavigationLayer@CNavQuadTree@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A85870, 97 bytes, `__fastcall` template of the shared header (first argument ecx, second edx, the rest on the stack), `ret 0xc`.
// Identity: caller 00a85ec0 std::vector<CNavQuadTree::CNavigationLayer, std::allocator<CNavQuadTree::CNavigationLayer>>::resize; binder ??$__copy@PAVCNavigationLayer@CNavQuadTree@@PAV12@H@std@@YIPAVCNavigationLayer@CNavQuadTree@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
// Body: the STLport 4.6 template from the shared model rebuild/include/stlport/fable_containers.h, explicitly instantiated over CNavQuadTree::CNavigationLayer.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREE
#include "engine/CNavQuadTree.h"
template CNavQuadTree::CNavigationLayer* __fastcall std::__copy<CNavQuadTree::CNavigationLayer*, CNavQuadTree::CNavigationLayer*, int>(CNavQuadTree::CNavigationLayer*, CNavQuadTree::CNavigationLayer*, CNavQuadTree::CNavigationLayer*, const std::random_access_iterator_tag&, int*);
