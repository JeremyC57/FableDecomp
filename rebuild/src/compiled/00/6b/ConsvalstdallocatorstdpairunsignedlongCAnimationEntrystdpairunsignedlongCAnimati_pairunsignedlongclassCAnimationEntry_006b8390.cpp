// CEnvironmentSpellEffectInterpolator::DisplacementMonochromeEffectColourFadeOut(float time, void* handle) -- let the displacement entry of the screen-effect stack fade out
// Leaf: ?DisplacementMonochromeEffectColourFadeOut@CEnvironmentSpellEffectInterpolator@@QAEXMPAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B8390.
// Callees: NScreenEffect::CScreenEffectPriorityStack::DeleteDisplacementEntry(void*, float) @ 0x00881860 on the stack at +0x90.
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_DELETE_ENTRIES
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_SCRIPTFORWARDS
#include "engine/CEnvironmentSpellEffectInterpolator.h"

void CEnvironmentSpellEffectInterpolator::DisplacementMonochromeEffectColourFadeOut(float time, void* handle)
{
    ScreenEffectPriorityStack.DeleteDisplacementEntry(handle, time);
}
