// CNavQuadTree::CNavigationLayer::~CNavQuadTree::CNavigationLayer() -- destroy the object vectors at +0x18 and +0xc (each: the range destroy, then the block freed), then free the POD vector at +0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A851E0, length 86 bytes.
// Callees: the range destroys @ 0x00A83420 and @ 0x00A827D0 (`__fastcall`: first, last, the allocator tag by reference, its temporary homed in a dead frame byte `lea eax,[esp+7]`), free @
// 0x00BFEA14 three times. Shape: a one-word frame (`push ecx`) for the tag; members destroyed in reverse declaration order; the last block pointer is loaded into
// esi. The chunk label is propagated; the class is named by address.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a851e0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
