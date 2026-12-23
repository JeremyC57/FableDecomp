// std::__copy for CSubtitleRenderer::CEmbeddedGraphic -- STLport 4.6
// Leaf: ??$__copy@PAVCEmbeddedGraphic@CSubtitleRenderer@@PAV12@H@std@@YIPAVCEmbeddedGraphic@CSubtitleRenderer@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004936BA, 41 bytes, `ret 0Ch`.
// Callees: none (each 16-byte record is assigned as a `movsd` x4 block copy through esi/edi).
// stack (both callers push `0`, `lea eax,[ebp+0Bh]`, result). The result pointer lives in its argument slot
// Callers: 0x004939AA (a `copy` forwarder) and 0x00493E2C (vector::erase(first, last): `__copy(last, finish,
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type (draft, not compiled).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDED
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C2DVector.h"
#include "engine/CSubtitleRenderer.h"
template CSubtitleRenderer::CEmbeddedGraphic* __fastcall std::__copy<CSubtitleRenderer::CEmbeddedGraphic*, CSubtitleRenderer::CEmbeddedGraphic*, int>(CSubtitleRenderer::CEmbeddedGraphic*, CSubtitleRenderer::CEmbeddedGraphic*, CSubtitleRenderer::CEmbeddedGraphic*, const std::random_access_iterator_tag&, int*);
