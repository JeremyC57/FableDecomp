// CEngineMeshEffectOutlineSmooth::CEngineMeshEffectOutlineSmooth(float width, float fade, const CRGBColour& colour, unsigned char a, long b, long c) -- the smooth mesh-outline effect: the outline base's fields (ref 1, no owner, widths, colour, three option bytes) under the smooth vtable
// Leaf: ??0CEngineMeshEffectOutlineSmooth@@QAE@MMABVCRGBColour@@EJJ@Z
// Naming (NF541, 2026-11-30): FableWin.pdb (one PDB set: used as proven, owner 2026-11-30; not in Ego_r), the spelling engine/CEngineMeshEffect.h declares (NF533-1): the last two arguments
//   are long (texture alpha reference / bias; were unsigned char), narrowed into the base's byte fields. Was
//   ??0CEngineMeshEffectOutlineSmooth@@QAE@MMABVCRGBColour@@EEE@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C3000, length 103 bytes (112 with padding). No calls.
// Label: the manifest's "CEnginePrimitive2DText::CEnginePrimitive2DText" is propagated; the two vtable stores name the class
// (rtti-vtables.tsv): 0x01239848 = CEngineMeshEffectOutlineBase (the inlined base constructor), 0x01239854 =
// CEngineMeshEffectOutlineSmooth (stored last).
// Shape: six stack arguments (`ret 18h`); the base constructor stores its vtable, +4 = 1, +8 = 0, the two dword arguments at
// +0xC/+0x10 (scheduled first), copies the CRGBColour reference into +0x14 and the three byte arguments into +0x18..+0x1A.
// The colour copy loads all four bytes before storing any (one spilled into the dead first-argument slot): its copy
// constructor forwards the four channels to an inline Set(r, g, b, a), whose right-to-left argument evaluation fixes the
// load order A, B, G, R. Member names past the PDB-less layout are descriptive.
// Shared headers (P4A round 23, the CIVCountedPointeeBase unit): the row-local CRGBColour / outline-base models give way to
//   engine/CEngineMeshEffect.h with its INLINE_CTORS opt-in (inline CEngineMeshEffect and CEngineMeshEffectOutlineBase constructors over the
//   inline CIVCountedPointeeBase one) and engine/CRGBColour.h's original declarations (copy constructor through Initialise). Same bytes.
//   This TU now emits ??_7 and ??_G of CEngineMeshEffect, CEngineMeshEffectOutlineBase and CEngineMeshEffectOutlineSmooth: the deleting
//   destructors at 0x004C2F50 / 0x004C2FE0 / 0x004C3070 are its thin rows.
#include "rebuild_abi.h"
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CENGINEMESHEFFECT
#define FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
#define FABLE_RETAIL_CENGINEMESHEFFECT_OUTLINESMOOTH
#define FABLE_RETAIL_CENGINEMESHEFFECT_INLINE_CTORS
#include "engine/CEngineMeshEffect.h"

CEngineMeshEffectOutlineSmooth::CEngineMeshEffectOutlineSmooth(float widthWorldSpace, float widthScreenSpace, const CRGBColour& colour,
                                                               unsigned char stencilBit, long textureAlphaRef, long textureAlphaBias)
    : CEngineMeshEffectOutlineBase(widthWorldSpace, widthScreenSpace, colour, stencilBit, MESH_EFFECT_OUTLINE_SMOOTH, textureAlphaRef,
                                   textureAlphaBias)
{
}
