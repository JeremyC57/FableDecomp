// CEnvironmentSpellEffectInterpolator::GetRadialBlurParam(void*) const -- the parameters of an entry of the screen effect stack
// Leaf: ?GetRadialBlurParam@CEnvironmentSpellEffectInterpolator@@QBE?AUCRadialBlurParams@CEnvironmentSpellEffectInterface@@PAX@Z
// Retail:
//   mov eax,[esp+8]      ; p2
//   push esi
//   mov esi,[esp+8]      ; p1
//   push eax             ; p2
//   push esi             ; p1
//   add ecx,0x90         ; &this->inner
//   call 0x880f60        ; inner.ctor(p1, p2)
//   mov eax,esi          ; return p1
//   ret 8
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_RADIALBLUR_CTORS
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_RADIALBLURPARAMS_ONE
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_BULLETTIME_PASS23
#include "engine/CEnvironmentSpellEffectInterpolator.h"

CEnvironmentSpellEffectInterface::CRadialBlurParams CEnvironmentSpellEffectInterpolator::GetRadialBlurParam(void* handle) const
{
    return ScreenEffectPriorityStack.GetRadialBlurParam(handle);
}
