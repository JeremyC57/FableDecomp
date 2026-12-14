// CMarkerVector_00a85f30::resize(unsigned int count) -- resize the marker vector to `count` copies of a zeroed 0x28-byte marker (nine words and a flag byte at +0x25), then destroy the template marker
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A85F30, length 69 bytes.
// Callees: vector<marker>::resize(unsigned int, const marker&) @ 0x00A85EC0 (on `this`), the marker's destructor @ 0x00A851E0 (on the local; manifest
// "CEngineScreenEffectOutlineGlow::FinishWithDynamicTextures" is propagated). Shape: the nine words and the byte are zeroed through eax before the pushes
// (an inline constructor), the destructor runs on the local after the resize returns. The chunk label "CEngine::ClipBox" is propagated; the class is named
// by address.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a85f30 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?resize@?$vector@VCNavigationLayer@CNavQuadTree@@V?$allocator@VCNavigationLayer@CNavQuadTree@@@std@@@std@@QAEXI@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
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
template void vector<Layer>::resize(unsigned int);
}
