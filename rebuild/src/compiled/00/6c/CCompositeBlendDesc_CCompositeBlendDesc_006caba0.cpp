// CCompositeBlendDesc::CCompositeBlendDesc(ECompositeBlendType, unsigned long, const CRGBColour&, const CRGBColour&) -- a composite-texture blend layer: blend type, texture index and the diffuse/specular colours copied from the references
// Leaf: ??0CCompositeBlendDesc@@QAE@W4ECompositeBlendType@@KABVCRGBColour@@1@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CABA0, length 90 bytes. No callees.
// The manifest label "CQuestInfoElementBar::CQuestInfoElementBar" is propagated and rejected: the object has no
// vtable and is 16 bytes -- PDB CCompositeBlendDesc {TextureIndex +0, BlendType +4, DiffuseColour +8,
// SpecularColour +0xc}; the only caller is CTCHeroMorph::AddCompositeTexture (0x0071DC95), which builds the
// descriptor on its frame. The first argument lands at +4 (BlendType), the second at +0 (TextureIndex).
// Shape: each colour is copied with all four bytes loaded before any store (A first, then B -- spilled into the
// dead argument slot [esp+0Ch] -- then G and R): the copy goes through an inline helper taking the four channel
// values (r, g, b, a), evaluated right to left; the channels sit B, G, R, A in memory (D3DCOLOR order).
// B_SH_MORPHS (2026-12-22): the body is the inline constructor of engine/CCompositeBlendDesc.h, kept by one out-of-line use (strong becomes pick-any, bytes unchanged).
// DRAFT (SR17, not compiled). Strong -> pick-any, rule 3 form (b): the body is the inline constructor engine/CCompositeBlendDesc.h already holds behind the switch below. Keep the header comment block of the landed row.
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_ORIGINAL_CTOR_PASS26
#include "engine/CCompositeBlendDesc.h"

// Fidelity: scaffolding, not retail: the smallest out-of-line use of the inline constructor, with inline expansion switched off for this one
// helper, so that this object emits it as a pick-any COMDAT (the form of the landed 0x0041C780). Nothing calls it.
namespace {
#pragma inline_depth(0)
void ReferenceCompositeBlendDescCtor(const CRGBColour& colour)
{
    CCompositeBlendDesc description(COMPOSITE_BLEND_NULL, 0, colour, colour);
}
#pragma inline_depth()
}
