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
