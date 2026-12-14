// Leaf: ?reserve@?$vector@VCNavigationLayer@CNavQuadTree@@V?$allocator@VCNavigationLayer@CNavQuadTree@@@std@@@std@@QAEXI@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CNAVQUADTREE
#include "engine/CNavQuadTree.h"

typedef CNavQuadTree::CNavigationLayer Layer;
template void std::vector<Layer>::reserve(unsigned int);
