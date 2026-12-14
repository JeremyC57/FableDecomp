// Leaf: ??1CNavigationLayer@CNavQuadTree@@QAE@XZ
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
// Fidelity: scaffolding, not retail. Reference the implicit layer destructor.
namespace {
template<class T> struct LayerLifetime {
    static void Destroy(T* value) { value->~T(); }
};
template struct LayerLifetime<Layer>;
}
