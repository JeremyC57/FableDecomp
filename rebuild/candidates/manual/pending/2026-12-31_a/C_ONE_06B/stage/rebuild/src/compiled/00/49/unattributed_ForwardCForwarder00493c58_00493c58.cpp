// std::__copy_ptrs<CSubtitleRenderer::CEmbeddedHighlight*, CSubtitleRenderer::CEmbeddedHighlight*>(first, last, result, const __false_type&) -- STLport 4.6 _algobase.h: hand the range to __copy with the random-access tag
// Leaf: ??$__copy_ptrs@PAVCEmbeddedHighlight@CSubtitleRenderer@@PAV12@@std@@YIPAVCEmbeddedHighlight@CSubtitleRenderer@@PAV12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00493C58, 21 bytes, __fastcall, `ret 8`; frame-pointer size TU, the tag temporary is homed at `[ebp+0Bh]`.
// Name: same body and forwarding as the landed __copy_ptrs instances (0x00433D75, 0x005C1474); it calls __copy<CEmbeddedHighlight*, CEmbeddedHighlight*, int> 0x00493A5A.
//   Unreferenced in retail. Was the forwarder of a made-up class; bytes unchanged.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDED
#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDEDHIGHLIGHT_NATURAL_PACK
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/CSubtitleRenderer.h"
typedef CSubtitleRenderer::CEmbeddedHighlight CHighlight;
template CHighlight* __fastcall std::__copy_ptrs<CHighlight*, CHighlight*>(CHighlight*, CHighlight*, CHighlight*, const std::__false_type&);
