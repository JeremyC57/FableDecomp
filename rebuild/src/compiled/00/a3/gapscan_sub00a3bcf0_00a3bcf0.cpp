// CBaseRenderer::PrepareRender() -- empty hook (DirectShow BaseClasses)
// Leaf: ?PrepareRender@CBaseRenderer@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3BCF0, thiscall.
// Name: descriptive (SDK). renbase.h has this member with an empty inline body; retail CTextureRenderer vftable 0x0129D08C holds the row at slot 20,
//   the member's place in the header's declaration order, between landed slots. No PDB set lists it.
#define FABLE_RETAIL_CBASEVIDEORENDERER
#include "engine/CBaseVideoRenderer.h"
void CBaseRenderer::PrepareRender()
{
}
