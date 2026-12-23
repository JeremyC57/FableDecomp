// std::vector<CSubtitleRenderer::CEmbeddedHighlight>::_M_clear() -- STLport 4.6 _vector.h: destroy the elements, then free the block
// Leaf: ?_M_clear@?$vector@VCEmbeddedHighlight@CSubtitleRenderer@@V?$allocator@VCEmbeddedHighlight@CSubtitleRenderer@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004940E3, 35 bytes, thiscall; size TU
// Identity: its only caller is _M_insert_overflow 0x004941F2 of this vector; the element is that of CSubtitleRenderer::EmbeddedHighlights (Ego_r.pdb).
// Callees: __destroy_aux<CSubtitleRenderer::CEmbeddedHighlight*> (bound at 0x004940AC), free 0x00BFEA14.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDED
#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDEDHIGHLIGHT_NATURAL_PACK
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C2DVector.h"
#include "engine/CSubtitleRenderer.h"
#pragma optimize("s", on)
template void std::vector<CSubtitleRenderer::CEmbeddedHighlight>::_M_clear();
