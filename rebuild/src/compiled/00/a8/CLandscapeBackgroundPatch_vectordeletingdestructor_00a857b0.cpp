// CNavQuadTree::CNavigationLayer::`scalar deleting destructor'(unsigned int)
// Leaf: ??_GCNavigationLayer@CNavQuadTree@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A857B0; unreferenced in retail (no call, no data).
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_NAV_AREA_INITIALISE_PASS30
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "engine/CNavQuadTree.h"
namespace {
// Fidelity: scaffolding, not retail: makes the compiler emit the scalar deleting destructor.
void DeleteLayer(CNavQuadTree::CNavigationLayer* layer) { delete layer; }
}
