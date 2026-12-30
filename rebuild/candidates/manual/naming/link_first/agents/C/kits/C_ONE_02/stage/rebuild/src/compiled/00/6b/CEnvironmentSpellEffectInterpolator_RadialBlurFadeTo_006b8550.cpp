// CEnvironmentSpellEffectInterpolator::RadialBlurFadeTo(float duration, ScreenEffectPriority priority, const C3DVector& threshold_colour, float length, const C3DVector& intensity_colour, float fade, float range, float twist) -- build a radial-blur parameter block (opaque colours from the two vectors) and forward to the block overload
// Leaf: ?RadialBlurFadeTo@CEnvironmentSpellEffectInterpolator@@QAEPAXMW4ScreenEffectPriority@NScreenEffect@@ABVC3DVector@@M1MMM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B8550, length 123 bytes (+ int3 padding), `ret 20h`.
// Callees: the block overload @ 0x006B84E0 (`this` in ecx passed straight through). Callers: the six-float overload 0x006B8730,
// CTCBulletTime::PlayCreatureOnHitEffect 0x0079C750 and CGameScriptInterface::RadialBlurFadeTo 0x008900D0.
// Shape: the parameter block stores Fade before Length (statement order), so VC7.1 loads Fade into eax and Length into edx as retail; the four scalars are stored
// first, then the two vectors copied dword by dword (intensity, then threshold), the three argument pushes, and only then the two 1.0f alpha immediates.
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_RADIALBLUR_CTORS
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_RADIALBLURFADETO_VECTOR
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_RADIALBLURFADETO_ONE
#include "engine/CEnvironmentSpellEffectInterpolator.h"

void* CEnvironmentSpellEffectInterpolator::RadialBlurFadeTo(float duration, NScreenEffect::ScreenEffectPriority priority, const C3DVector& threshold_colour, float length,
                                                           const C3DVector& intensity_colour, float fade, float range, float twist)
{
    CEnvironmentSpellEffectInterface::CRadialBlurParams params;
    params.Fade = fade;
    params.Length = length;
    params.Range = range;
    params.Twist = twist;
    params.IntensityColour.R = intensity_colour.X;
    params.IntensityColour.G = intensity_colour.Y;
    params.IntensityColour.B = intensity_colour.Z;
    params.IntensityColour.A = 1.0f;
    params.ThresholdColour.R = threshold_colour.X;
    params.ThresholdColour.G = threshold_colour.Y;
    params.ThresholdColour.B = threshold_colour.Z;
    params.ThresholdColour.A = 1.0f;
    return RadialBlurFadeTo(duration, priority, params);
}
