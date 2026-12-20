// Leaf: ??0CEnginePrimitiveParticleSprite@@QAE@_KKABVC3DVector@@ABVC2DVector@@MABVCRGBColour@@W4EEngineInterpolationSet@@@Z
// CEnginePrimitiveParticleSprite::CEnginePrimitiveParticleSprite(unsigned __int64, unsigned long, const C3DVector&, const C2DVector&, float, const CRGBColour&, EEngineInterpolationSet) -- primitive type 0x16: frame, world position, size, angle and colour
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AFE2A0, length 116 bytes (+ int3 padding). No callees.
// Signature from Ego_r.pdb: ??0CEnginePrimitiveParticleSprite@@QAE@_KKABVC3DVector@@ABVC2DVector@@MABVCRGBColour@@W4EEngineInterpolationSet@@@Z
// (8 stack words, `ret 20h`); the leading 64-bit primitive handle is not stored.
// Layout = PDB CEnginePrimitiveParticleSprite (0x2c): CEnginePrimitive base {Type +0, InterpolationSet +4,
// ThemeChannelDesc +8}, Frame +0xc, WorldPos +0x10, Size +0x1c, Angle +0x24, Colour +0x28.
// Shape: base inline constructor (interpolation set argument, type immediate, three zero channel bytes), vectors
// copied memberwise through one register per dword, the colour through the inline Set(r, g, b, a) copy.
// Name (B_PARTPRIM_1, link-first group 2): moved onto engine/CEnginePrimitiveParticleSprite.h, whose constructor carries the PDB signature
//   (EEngineInterpolationSet last, as its caller 0x00AFCC30 binds); the row was a local model with a `long` last parameter.
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#include <new>
#define FABLE_RETAIL_CRGBCOLOUR
#include "engine/CEnginePrimitiveEnums.h"
#include "engine/CEnginePrimitiveParticleSprite.h"

// Home form (a) (rule 3, B_PARTPRIM_1): PreparePrimitives 0x00AFCC30 (and 0x00B03CA0 for the line) define this constructor in their
//   TUs too (noinline, pick-any there), so the home is an inline body emitted as this row's pick-any COMDAT by the helper below.
inline CEnginePrimitiveParticleSprite::CEnginePrimitiveParticleSprite(unsigned __int64 id, unsigned long frame, const C3DVector& world_pos,
                                                               const C2DVector& size, float angle, const CRGBColour& colour,
                                                               EEngineInterpolationSet interpolation_set)
    : CEnginePrimitive(ENGINE_PRIMITIVE_PARTICLE_SPRITE, id, interpolation_set)
    , Frame(frame)
    , WorldPos(world_pos)
    , Size(size)
    , Angle(angle)
    , Colour(colour)
{
}
namespace {   // Fidelity: scaffolding, not retail (emits the inline constructor as this row's COMDAT)
#pragma inline_depth(0)
template<int N> struct CEmitCEnginePrimitiveParticleSpriteCtor {
    static void Construct(void* p, unsigned __int64 id, unsigned long frame, const C3DVector& world_pos, const C2DVector& size, float angle, const CRGBColour& colour, EEngineInterpolationSet interpolation_set) { ::new(p) CEnginePrimitiveParticleSprite(id, frame, world_pos, size, angle, colour, interpolation_set); }
};
template struct CEmitCEnginePrimitiveParticleSpriteCtor<0>;
#pragma inline_depth()
}
