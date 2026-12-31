// Leaf: ?ClearScreenFilters@CEnvironmentSpellEffectInterpolator@@QAEXXZ
// CEnvironmentSpellEffectInterpolator::ClearScreenFilters() -- clears the screen effect priority stack at +0x90 (sibling jump)
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B8410, 11 bytes: add ecx,0x90 ; jmp NScreenEffect::CScreenEffectPriorityStack::Clear 0x00881210.
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_CLEAR_ONE
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_CLEARSCREENFILTERS_ONE
#include "engine/CEnvironmentSpellEffectInterpolator.h"

void CEnvironmentSpellEffectInterpolator::ClearScreenFilters()
{
    ScreenEffectPriorityStack.Clear();
}
