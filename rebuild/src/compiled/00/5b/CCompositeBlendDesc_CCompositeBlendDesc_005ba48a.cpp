// CCompositeBlendDesc::CCompositeBlendDesc(const CCompositeBlendDesc&) -- memberwise copy: TextureIndex, BlendType, then the two CRGBColour members through their four-channel Set
// Leaf: ??0CCompositeBlendDesc@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BA48A, length 91 bytes.
// No callees. Layout = Ego_r.pdb CCompositeBlendDesc (16 bytes): TextureIndex +0, BlendType +4,
// DiffuseColour +8, SpecularColour +0xc. The two dwords are copied as plain moves; each colour's copy
// constructor goes through the inline Set(r, g, b, a) (landed shape 0x0043F490): all four channel
// bytes are loaded before any is stored and the stores land in R, G, B, A order, which with the
// D3DCOLOR byte layout (B, G, R, A) gives the retail permutation. The body keeps a frame pointer and
// spills two of the channel bytes (one to its single local slot, one into the dead high byte of the
// argument slot at [ebp+0Bh]) while still using ebx freely: an `optimize("s", on)`
// translation unit, as the other NUISystem/engine data-description files.
// B_SH_MORPHS (2026-12-22): the body is the size-mode copy constructor of engine/CCompositeBlendDesc.h, kept by taking an out-of-line use (strong becomes pick-any, bytes unchanged).
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_OWNER_PASS26
#include "engine/CCompositeBlendDesc.h"
namespace {
#pragma inline_depth(0)
// Fidelity: scaffolding, not retail
void EmitCompositeBlendDescCopy(const CCompositeBlendDesc* p)
{
    CCompositeBlendDesc copy(*p);
}
#pragma inline_depth()
}
