// Leaf: ?RadialBlurFadeTo@CEnvironmentSpellEffectInterpolator@@QAEPAXMW4ScreenEffectPriority@NScreenEffect@@ABUCRadialBlurParams@CEnvironmentSpellEffectInterface@@@Z
// WN1C wfn1 header-lane probe (2026-12-01): the engine headers' retail branch (FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL) declares the
//   PDB InsertRadialBlurEntry (0x00881690), but engine/CEnvironmentSpellEffectInterpolator.h declares no 3-argument RadialBlurFadeTo
//   (only the PASS27 8-float overload), so the PDB self cannot be defined against the shared header.
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_BULLETTIME_PASS23
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CEnvironmentSpellEffectInterface.h"
#include "engine/CEnvironmentSpellEffectInterpolator.h"
void* CEnvironmentSpellEffectInterpolator::RadialBlurFadeTo(float duration, NScreenEffect::ScreenEffectPriority priority,
    const CEnvironmentSpellEffectInterface::CRadialBlurParams& params)
{
    CEnvironmentSpellEffectInterface::CRadialBlurPositionParams position;
    return ScreenEffectPriorityStack.InsertRadialBlurEntry(duration, params, position, priority);
}
