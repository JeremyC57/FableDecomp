#ifndef FABLE_ENGINE_PARTICLE_INTERPOLATION_H
#define FABLE_ENGINE_PARTICLE_INTERPOLATION_H
#ifdef FABLE_RETAIL_CPSCATTRACTOR_INTERPOLATE_PASS30
#include "engine/C3DVector.h"
#include "engine/GFFloatToLongNear.h"
namespace NParticleEngine {
inline bool FABLE_FASTCALL GFInterpolate(bool from, bool to, float interpolate)
{
    return interpolate > 0.5f ? to : from;
}
inline unsigned long FABLE_FASTCALL GFInterpolateVectorParams(unsigned long from, unsigned long to, float interpolate)
{
    return interpolate > 0.5f ? to : from;
}
inline unsigned long FABLE_FASTCALL GFInterpolateUpdateParams(unsigned long from, unsigned long to, float interpolate)
{
    return interpolate > 0.5f ? to : from;
}
inline float FABLE_FASTCALL GFInterpolate(float from, float to, float interpolate)
{
    return from * (1.0f - interpolate) + to * interpolate;
}
inline long FABLE_FASTCALL GFInterpolate(long from, long to, float interpolate)
{
    return GFFloatToLongNear(from * (1.0f - interpolate) + to * interpolate);
}
inline C3DVector FABLE_FASTCALL GFInterpolate(const C3DVector& from, const C3DVector& to, float interpolate)
{
    return from * (1.0f - interpolate) + to * interpolate;
}
}
#endif
#ifdef FABLE_RETAIL_NPARTICLEENGINE_GFINTERPOLATE_ULONG
// Add-only opt-in (b1208 run 20, row 0x00B22F30 GFInterpolateArray<unsigned long>): FableWin.pdb ?GFInterpolate@NParticleEngine@@YIKKKM@Z
// (the unsigned long overload GFInterpolateArray<unsigned long> calls per element, FableWin 0x02F60CC3), inline in retail: both ends
// converted unsigned (`fild` plus the 2^32 fix-up), blended, rounded by the engine's float-to-long (`fstp ; fld ; fistp dword`,
// 0x00B22FE1..0x00B22FE9).
#include "engine/GFFloatToLongNear.h"
namespace NParticleEngine {
inline unsigned long FABLE_FASTCALL GFInterpolate(unsigned long from, unsigned long to, float interpolate)
{
    return GFFloatToLongNear(from * (1.0f - interpolate) + to * interpolate);
}
}
#endif
#ifdef FABLE_RETAIL_NPARTICLEENGINE_GFINTERPOLATEASFLAGS
// Add-only opt-in (MC2, row 0x00B122C0 CPSCEmitterGeneric::InterpolateTo): FableWin.pdb / Ego_r.pdb ?GFInterpolateAsFlags@NParticleEngine@@YIJJJM@Z,
// inline in retail: a flag / enum field is not blended but taken from the target past the halfway point (`fcomp 0.5 ; test ah,41h ; jne`,
// 0x00B122C7, the EmitterType bits). Body descriptive (retail's select).
#include "engine/GFFloatToLongNear.h"
namespace NParticleEngine {
inline long FABLE_FASTCALL GFInterpolateAsFlags(long from, long to, float interpolate)
{
    return interpolate > 0.5f ? to : from;
}
// FableWin.pdb / Ego_r.pdb ?GFInterpolate@NParticleEngine@@YIGGGM@Z (the unsigned short overload, inline: the 11-bit
// NonUniformScalingZ at 0x00B1291B, both ends zero-extended, no 2^32 fix-up, rounded by the engine's float-to-long).
inline unsigned short FABLE_FASTCALL GFInterpolate(unsigned short from, unsigned short to, float interpolate)
{
    return (unsigned short)GFFloatToLongNear(from * (1.0f - interpolate) + to * interpolate);
}
}
#endif
#endif
