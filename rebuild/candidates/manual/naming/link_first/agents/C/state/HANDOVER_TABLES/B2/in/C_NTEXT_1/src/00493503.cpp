// std::allocator<CSubtitleRenderer::CEmbeddedHighlight>::allocate(unsigned int n, const void*) -- room for n highlights, no block for 0
// Leaf: ?allocate@?$allocator@VCEmbeddedHighlight@CSubtitleRenderer@@@std@@QAEPAVCEmbeddedHighlight@CSubtitleRenderer@@IPBX@Z
// Name: no PDB lists this instance; the STLport 4.6 name on the proven types. Retail: Fable.exe (TLC, VC7.1) @ 0x00493503, 28 bytes.
// The caller 0x004939BF gives the element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDED
#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDEDHIGHLIGHT_NATURAL_PACK
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/CSubtitleRenderer.h"
#pragma optimize("s", on)

template CSubtitleRenderer::CEmbeddedHighlight* std::allocator<CSubtitleRenderer::CEmbeddedHighlight>::allocate(unsigned int, const void*);
