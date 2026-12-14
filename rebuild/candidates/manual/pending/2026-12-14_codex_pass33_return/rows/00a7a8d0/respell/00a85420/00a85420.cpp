// Leaf: ??$__uninitialized_copy@PAVCNavigationLayer@CNavQuadTree@@PAV12@@std@@YIPAVCNavigationLayer@CNavQuadTree@@PAV12@00ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CNAVQUADTREE
#include "engine/CNavQuadTree.h"

typedef CNavQuadTree::CNavigationLayer Layer;
template Layer* FABLE_FASTCALL std::__uninitialized_copy(Layer*, Layer*, Layer*, const std::__false_type&);
