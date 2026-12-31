// NParticleEngine::CPSCRenderSprite::GetComponentCost(CParticleSystemCost& cost, const CParticleSystem& system, float particleCount, float) -- vtable slot 20: a sprite renderer adds its crossed-sprite polygons and the (system-scaled) sprite area per particle; a trail adds two polygons per particle and its scaled width x length
// Leaf: ?GetComponentCost@CPSCRenderSprite@NParticleEngine@@UAEXAAVCParticleSystemCost@2@ABVCParticleSystem@2@MM@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Flags: /O2 /Oy /W3
// Retail-asm: 0x00AF9125 `fld dword ptr [esp+1Ch]` + 0x00AF9129 `fistp dword ptr [esp+18h]` -- the engine's inline-assembly float-to-long helper (the landed FloatToLong of CPSCEmitterGeneric::GetRandomRadius 0x00B102C0): the scaled size stored to the helper's by-value copy and reloaded for a bare dword fistp; VC7.1 `(long)x` calls __ftol2.
// Helper (2026-11-03 asm twins): the retail inline-asm block is the shared engine/GFFloatToLongNear.h (two-path: the byte-matching asm, and a FABLE_PORTABLE C++ twin); this row carries no asm of its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF90C0, 588 bytes, `ret 10h` (no catalog length: extent from the retail bytes, BOUNDS_FIX.tsv).
// Name: FableWin.pdb/Ego_r.pdb ?GetComponentCost@CPSCRenderSprite@NParticleEngine@@UAEXAAVCParticleSystemCost@2@ABVCParticleSystem@2@MM@Z
//   (the slot-20 spelling of the landed CPSCLight/CPSCOrbit/CPSCSpline GetComponentCost) + the manifest row (CPSCRenderSprite::GetComponentCost).
// Callee: CParticleSystem::ScaleParticleDimensions(float&) const @ 0x00AF8F80 (Ego_r.pdb QBEXAAM; NAME_FIXES.tsv: the reloc
//   binding and the landed definition are non-const). Its body is in view through engine/CParticleSystem.h: that is what
//   gives retail's frame (two frame words, the quantiser temps in the dead cost/system argument slots); declared-only it
//   takes a third frame word. Land the GetComponentCost leaf only.
// Layout: Ego_r.pdb CPSCRenderSprite bitfields (dword +0x20: BlendMode..Flags..FadeInEndInteger; +0x24 TrailLengthInteger at
//   bit 10; +0x28 NoCrossedSprites bit 10, StartRenderSize bit 15; +0x2c EndRenderSize bit 7; +0x30 TrailWidth bit 21);
//   CParticleSystemCost as the landed CPSCLight::GetComponentCost.
// Constants: 4294967296.0f 0x0122DCB4, 1/2047 0x0129F65C, 20.0f 0x0122F160, 1.0f 0x0122DED8, 10.0f 0x01237F0C, 2.0f 0x0122DCDC,
//   1/1023 0x0129EF84, 0.001f 0x01266300, 0.5f 0x0122F59C (read from the binary).
#include "fable_compiler.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_SCALE
#define FABLE_RETAIL_CPARTICLESYSTEM_SCALEPARTICLEDIMENSIONS_FLOAT_INLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
class CPersistContext;
class CEmitterDatabaseSerialiseInfo;
class CDataInputStream;
class CDataOutputStream;
#include "engine/C3DBoundingSphere.h"
#include "engine/CParticleUpdateParameters.h"
#include "engine/CParticleSystem.h"
#define FABLE_RETAIL_CPSCRENDERSPRITE_ALLOC
#include "engine/CPSCRenderSprite.h"
#include "engine/GFFloatToLongNear.h"

namespace NParticleEngine {

class CParticleSystemCost { public:
    float PolyCount;                        // +0x00
    float PixelCount;                       // +0x04
    float LightCount;                       // +0x08
    float RenderCost;                       // +0x0c
    float SetupCost;                        // +0x10
    float LightCost;                        // +0x14
};

static FABLE_FORCEINLINE float RoundToDecimals(float value, long decimals)
{
    float scale = 1.0f;
    long i = decimals;
    do
        scale *= 10.0f;
    while (--i);
    float scaled = value * scale;
    return GFFloatToLongNear(scaled) / scale;
}

void CPSCRenderSprite::GetComponentCost(CParticleSystemCost& cost, const CParticleSystem& system, float particleCount, float)
{
    if (SpriteBankIndex) {
        float start = (float)StartRenderSize * (1.0f / 2047.0f);
        float startSize = RoundToDecimals(start * 20.0f, 2);
        float end = (float)EndRenderSize * (1.0f / 2047.0f);
        float endSize = RoundToDecimals(end * 20.0f, 2);
        float size = startSize > endSize ? startSize : endSize;
        system.ScaleParticleDimensions(size);
        float polys = (Flags & 0x40) ? (float)(NoCrossedSprites * 2) : 2.0f;
        polys *= particleCount;
        cost.PolyCount += polys;
        cost.RenderCost += size * size * particleCount + polys;
    }
    if (TrailBankIndex) {
        float unit = (float)TrailWidth * (1.0f / 1023.0f);
        float width = RoundToDecimals(unit * 10.0f, 2);
        float polys = particleCount + particleCount;
        float length = (float)TrailLengthInteger * 0.001f;
        if (length > 2.0f)
            length = 2.0f;
        length *= 0.5f;
        system.ScaleParticleDimensions(width);
        system.ScaleParticleDimensions(length);
        float area = length * width * particleCount;
        cost.PolyCount += polys;
        cost.PixelCount += area;
        cost.RenderCost += area + polys;
    }
}

} // namespace NParticleEngine
