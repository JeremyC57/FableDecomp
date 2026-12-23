// std::__destroy_aux for CSubtitleRenderer::CEmbeddedHighlight -- STLport 4.6
// Leaf: ??$__destroy_aux@PAVCEmbeddedHighlight@CSubtitleRenderer@@@std@@YIXPAVCEmbeddedHighlight@CSubtitleRenderer@@0ABU__false_type@0@@Z
// Retail: Fable.exe @ 0x00440BA0, 35 bytes, __fastcall (first in ecx, last in edx, the __false_type tag by reference on
// element's only destructor call is ~CWideString (0x0099B510) on +0x00. Callers (0x004940D2 vector::erase,
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type (draft, not compiled).
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDED
#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDEDHIGHLIGHT_NATURAL_PACK
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C2DVector.h"
#include "engine/CSubtitleRenderer.h"
template void __fastcall std::__destroy_aux<CSubtitleRenderer::CEmbeddedHighlight*>(CSubtitleRenderer::CEmbeddedHighlight*, CSubtitleRenderer::CEmbeddedHighlight*, const std::__false_type&);
