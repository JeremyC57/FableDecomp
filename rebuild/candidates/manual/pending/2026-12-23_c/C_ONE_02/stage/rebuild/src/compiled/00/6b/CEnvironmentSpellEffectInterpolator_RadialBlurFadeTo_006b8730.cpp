// CEnvironmentSpellEffectInterpolator::RadialBlurFadeTo(float time, ScreenEffectPriority priority, float threshold, float length, float intensity, float fade, float range, float twist) -- grey threshold and intensity colours, then the vector overload
// Leaf: ?RadialBlurFadeTo@CEnvironmentSpellEffectInterpolator@@QAEPAXMW4ScreenEffectPriority@NScreenEffect@@MMMMMM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B8730, length 89 bytes.
// Callees: the vector overload @ 0x006B8550 (on `this`, ecx passed straight through). Shape: a 0x18-byte frame holding the two temporaries built as dword
// copies of the argument slots, eight pushes last-first; `add esp,18h ; ret 20h`.
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#define FABLE_RETAIL_BATTLECHARGE_RADIAL_FLOAT_PASS27
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_RADIALBLURFADETO_VECTOR
#include "engine/CEnvironmentSpellEffectInterpolator.h"

void* CEnvironmentSpellEffectInterpolator::RadialBlurFadeTo(float time, NScreenEffect::ScreenEffectPriority priority,
    float threshold, float length, float intensity, float fade, float range, float twist)
{
    return RadialBlurFadeTo(time, priority, C3DVector(threshold, threshold, threshold), length, C3DVector(intensity, intensity, intensity), fade, range, twist);
}
