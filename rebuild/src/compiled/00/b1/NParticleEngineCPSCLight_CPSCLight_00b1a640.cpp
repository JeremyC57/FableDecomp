// NParticleEngine::CPSCLight::CPSCLight() -- particle light component: CPSCBase base, lifetime/respawn timers and radii, the light flags (enabled + start colour), black fade colour, white start/mid/end colours, an empty primitive handle and an emptied user-point array
// Leaf: ??0CPSCLight@NParticleEngine@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B1A640, length 192 bytes. Vtable 0x012A0624 (RTTI NParticleEngine::CPSCLight).
// Callees: NParticleEngine::CPSCBase::CPSCBase @ 0x00AF2620, CBaseClass::CBaseClass @ 0x0099A2D0 (the handle's base),
//          SGI __copy<12-byte> @ 0x0074CA20 (the array's clear(): erase(begin, end) = `last = copy(end, end, begin)`,
//          __fastcall with the iterator tag by reference and a null Distance*).
// Layout: Ego_r.pdb NParticleEngine::CPSCLight (0x70 bytes) -- the retail offsets equal the PDB ones; the
// handle is CEnginePrimitiveHandle (vtable 0x0122F598: CBaseClass + a counted Data pointer), the array the
// engine's 12-byte CArray<C3DVector>.
// Shape: member initialisers in declaration order. The eight one-bit flags at +0x48 are all initialised,
// so they fold into a single byte store (0x24 = LightEnabled | LightUseStartColour); the three at +0x49
// share the byte with unnamed bits, hence the `and 0F8h`. CRGBColour's (r,g,b,a) ctor stores R, G, B, A
// into a B,G,R,A byte layout. The array constructor zeroes the three pointers and then clears; its third word
// is STLport's alloc proxy (a member with its own constructor): with three plain pointers VC7.1 forwards the
// zero stores into the __copy arguments, the proxy makes it re-load [esi+64h]/[esi+60h] as retail.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CPSCBASE_CTOR
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE
#define FABLE_RETAIL_CPSCLIGHT_CTOR
#include "engine/CPSCLight.h"

namespace NParticleEngine {
CPSCLight::CPSCLight()
    : LightLifeTimer(0)
    , LightRespawnDelayTimer(0)
    , LightIsAlive(false)
    , LightLifeSecs(5.0f)
    , LightRespawnDelaySecs(0.0f)
    , LightStartTime(0.0f)
    , LightTimelineSecs(0.0f)
    , LightStartRenderWorldRadius(1.0f)
    , LightEndRenderWorldRadius(1.0f)
    , LightAttenuationFactor(0)
    , LightFadeInEndInteger(0)
    , LightFadeOutBeginInteger(1000)
    , LightWorldRadiusFadeMinimum(0.0f)
    , LightColourFadeMinimum(0, 0, 0, 0xff)
    , LightWorldRadiusFadeEnable(false)
    , LightUseLifeSecs(false)
    , LightEnabled(true)
    , LightRespawns(false)
    , LightColourFadeEnable(false)
    , LightUseStartColour(true)
    , LightUseMidColour(false)
    , LightUseEndColour(false)
    , LightUseFadeColour(false)
    , LightUseTimelineSecs(false)
    , StartedTimer(false)
    , LightStartColour(0xff, 0xff, 0xff, 0xff)
    , LightMidColour(0xff, 0xff, 0xff, 0xff)
    , LightEndColour(0xff, 0xff, 0xff, 0xff)
{
    LightUserPointsArray.clear();
}
}
