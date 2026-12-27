// CEnvironmentSpellEffectInterpolator::CEnvironmentSpellEffectInterpolator(CEnvironmentSpellEffectInterface*, CEnvironment*) -- no fade and no theme transition is running
// Leaf: ??0CEnvironmentSpellEffectInterpolator@@QAE@PAVCEnvironmentSpellEffectInterface@@PAVCEnvironment@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B84B0, 41 bytes, `ret 8`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Callee: CScreenEffectPriorityStack::CScreenEffectPriorityStack 0x00881370.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_CTOR
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_CTOR
#include "engine/CEnvironmentSpellEffectInterpolator.h"

CEnvironmentSpellEffectInterpolator::CEnvironmentSpellEffectInterpolator(CEnvironmentSpellEffectInterface* spell_interface, CEnvironment* environment)
    : SpellInterface(spell_interface)
{
    RadialBlurFadeActive = false;
    ThemeTransitionActive = false;
    Environment = environment;
}
