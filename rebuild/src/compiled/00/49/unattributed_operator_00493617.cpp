// CSubtitleRenderer::CEmbeddedHighlight::CEmbeddedHighlight(const CEmbeddedHighlight& other) -- copy the text, the character index, the offset and the split flag (the compiler's own copy constructor)
// Leaf: ??0CEmbeddedHighlight@CSubtitleRenderer@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00493617, 45 bytes, thiscall, `ret 4`. Callee: CWideString::CWideString(const CWideString&) 0x0099B720.
// Name: all three PDB name sets. Four landed rows construct elements of CSubtitleRenderer::EmbeddedHighlights through it.
#pragma optimize("s", on)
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
namespace {
// Fidelity: scaffolding, not retail. The copy constructor is compiler-generated (no source line in FableWin.pdb); this use makes VC7.1 write it, as the
// pick-any copy that 0x00491AD2, 0x004941F2 and 0x004942C3 have too.
void CopyHighlight(const CSubtitleRenderer::CEmbeddedHighlight& other) { CSubtitleRenderer::CEmbeddedHighlight highlight(other); }
}
