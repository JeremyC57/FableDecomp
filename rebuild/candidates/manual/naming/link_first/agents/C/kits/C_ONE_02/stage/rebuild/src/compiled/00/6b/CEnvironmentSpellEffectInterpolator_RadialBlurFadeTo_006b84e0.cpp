// CEnvironmentSpellEffectInterpolator::RadialBlurFadeTo(float duration, ScreenEffectPriority priority, const CRadialBlurParams& params) -- insert a radial-blur entry whose two centres are the world origin
// Leaf: ?RadialBlurFadeTo@CEnvironmentSpellEffectInterpolator@@QAEPAXMW4ScreenEffectPriority@NScreenEffect@@ABUCRadialBlurParams@CEnvironmentSpellEffectInterface@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B84E0, 101 bytes (+ int3 padding).
// Callees: NScreenEffect::CScreenEffectPriorityStack::InsertRadialBlurEntry @ 0x00881690 on the stack at +0x90 (`add ecx,90h`).
// Shape: the position block is a 0x20-byte frame local; its two track words (1 = world space) are stored before the argument pushes and the six zero coordinates after them.
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_RADIALBLUR_CTORS
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_RADIALBLURFADETO_ONE
#include "engine/CEnvironmentSpellEffectInterpolator.h"

void* CEnvironmentSpellEffectInterpolator::RadialBlurFadeTo(float duration, NScreenEffect::ScreenEffectPriority priority, const CEnvironmentSpellEffectInterface::CRadialBlurParams& params)
{
    CEnvironmentSpellEffectInterface::CRadialBlurPositionParams position;
    position.AreaTrackPos = ENVIRONMENT_RADIAL_BLUR_TRACK_POSITION_WORLD_SPACE;
    position.BlurTrackPos = ENVIRONMENT_RADIAL_BLUR_TRACK_POSITION_WORLD_SPACE;
    position.AreaCenter.X = 0.0f;
    position.AreaCenter.Y = 0.0f;
    position.AreaCenter.Z = 0.0f;
    position.BlurCenter.X = 0.0f;
    position.BlurCenter.Y = 0.0f;
    position.BlurCenter.Z = 0.0f;
    return ScreenEffectPriorityStack.InsertRadialBlurEntry(duration, params, position, priority);
}
