// CEnvironmentSpellEffectInterpolator::CancelRadialBlurFade()
// Leaf: ?CancelRadialBlurFade@CEnvironmentSpellEffectInterpolator@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B8300.
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_CANCELRADIALBLURFADE_ONE
#include "engine/CEnvironmentSpellEffectInterpolator.h"

void CEnvironmentSpellEffectInterpolator::CancelRadialBlurFade()
{
    RadialBlurFadeActive = false;
}
