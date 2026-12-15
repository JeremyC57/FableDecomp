// Leaf: ?SetRadialBlurParams@CEnvironmentSpellEffectInterface@@QAEXABUCRadialBlurParams@1@_N@Z
// CEnvironmentSpellEffectInterface::SetRadialBlurParams(const CRadialBlurParams& params, bool interpolate) -- copy the record into the current slot and, unless interpolating, into the
// PrevFrame slot too (so the render-frame interpolation starts from it).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00884E90, `ret 8`. Name: Ego_r.pdb 0x008C48F0 / FableWin.pdb 0x02A56D40 (Environment_Spell_Effect_Interface.obj).
// Layout: engine/CEnvironmentSpellEffectInterface.h: current +0x04, PrevFrame +0x84 (48 bytes). Callee: none. Caller: CEnvironmentSpellEffectInterpolator::FrameUpdate 0x006B8640.
// PLAN3 G07: was a local CEnvironmentSpellEffectInterface / CRGBFloatColour model (the same layout); now the shared header.
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_SETTERS
#include "engine/CEnvironmentSpellEffectInterface.h"

void CEnvironmentSpellEffectInterface::SetRadialBlurParams(const CRadialBlurParams& params, bool interpolate)
{
    RadialBlurParams = params;
    if (!interpolate)
        PrevFrameRadialBlurParams = params;
}
