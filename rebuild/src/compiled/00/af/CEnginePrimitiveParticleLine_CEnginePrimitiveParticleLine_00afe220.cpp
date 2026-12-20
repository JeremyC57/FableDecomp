// CEnginePrimitiveParticleLine::CEnginePrimitiveParticleLine(unsigned __int64, const C3DVector&, const C3DVector&, const CRGBColour&, float, EEngineInterpolationSet) -- primitive type 0x15: start, end, colour and width
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AFE220, length 115 bytes (+ int3 padding). No callees.
// Label correction: the catalog calls this CEnginePrimitiveShadowedSpotLight (propagated); the body is the
// CEnginePrimitiveParticleLine constructor: Ego_r.pdb ??0CEnginePrimitiveParticleLine@@QAE@_KABVC3DVector@@1ABVCRGBColour@@MW4EEngineInterpolationSet@@@Z
// has exactly these 7 stack words (`ret 1Ch`) and the PDB layout (0x2c) matches every store: Start +0xc,
// End +0x18, Colour +0x24, Width +0x28 (the ShadowedSpotLight is 0x38 bytes with three floats after the colour).
// The 64-bit primitive handle is not stored. Shape: base inline constructor (interpolation set argument, type
// immediate, zero channel bytes), vectors copied memberwise, the colour through the inline Set(r, g, b, a) copy.
// Leaf: ??0CEnginePrimitiveParticleLine@@QAE@_KABVC3DVector@@1ABVCRGBColour@@MW4EEngineInterpolationSet@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Name (B_PARTPRIM_1, link-first group 2): moved onto engine/CEnginePrimitiveParticleLine.h, whose constructor carries the PDB signature
//   (EEngineInterpolationSet last, as its caller 0x00AFCC30 binds); the row was a local model with a `long` last parameter.
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#include <new>
#define FABLE_RETAIL_CRGBCOLOUR
#include "engine/CEnginePrimitiveEnums.h"
#include "engine/CEnginePrimitiveParticleLine.h"

// Home form (a) (rule 3, B_PARTPRIM_1): PreparePrimitives 0x00AFCC30 (and 0x00B03CA0 for the line) define this constructor in their
//   TUs too (noinline, pick-any there), so the home is an inline body emitted as this row's pick-any COMDAT by the helper below.
inline CEnginePrimitiveParticleLine::CEnginePrimitiveParticleLine(unsigned __int64 id, const C3DVector& start, const C3DVector& end,
                                                           const CRGBColour& colour, float width,
                                                           EEngineInterpolationSet interpolation_set)
    : CEnginePrimitive(ENGINE_PRIMITIVE_PARTICLE_LINE, id, interpolation_set)
    , Start(start)
    , End(end)
    , Colour(colour)
    , Width(width)
{
}
namespace {   // Fidelity: scaffolding, not retail (emits the inline constructor as this row's COMDAT)
#pragma inline_depth(0)
template<int N> struct CEmitCEnginePrimitiveParticleLineCtor {
    static void Construct(void* p, unsigned __int64 id, const C3DVector& start, const C3DVector& end, const CRGBColour& colour, float width, EEngineInterpolationSet interpolation_set) { ::new(p) CEnginePrimitiveParticleLine(id, start, end, colour, width, interpolation_set); }
};
template struct CEmitCEnginePrimitiveParticleLineCtor<0>;
#pragma inline_depth()
}
