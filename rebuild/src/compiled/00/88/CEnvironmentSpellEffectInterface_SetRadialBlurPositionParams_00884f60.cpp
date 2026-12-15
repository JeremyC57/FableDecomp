// Leaf: ?SetRadialBlurPositionParams@CEnvironmentSpellEffectInterface@@QAEXABUCRadialBlurPositionParams@1@_N@Z
// CEnvironmentSpellEffectInterface::SetRadialBlurPositionParams(const CRadialBlurPositionParams& params, bool interpolate) -- copy the record into the current slot and, unless interpolating, into the
// PrevFrame slot too (so the render-frame interpolation starts from it).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00884F60, `ret 8`. Name: Ego_r.pdb 0x008C49C0 / FableWin.pdb 0x02A56FF0 (Environment_Spell_Effect_Interface.obj).
// Layout: engine/CEnvironmentSpellEffectInterface.h: current +0x34, PrevFrame +0xB4 (32 bytes). Callee: none. Caller: CEnvironmentSpellEffectInterpolator::FrameUpdate 0x006B8640.
// PLAN3 G07: was a local CEnvironmentSpellEffectInterface / CRGBFloatColour model (the same layout); now the shared header.
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_SETTERS
#include "engine/CEnvironmentSpellEffectInterface.h"

void CEnvironmentSpellEffectInterface::SetRadialBlurPositionParams(const CRadialBlurPositionParams& params, bool interpolate)
{
    RadialBlurPositionParams = params;
    if (!interpolate)
        PrevFrameRadialBlurPositionParams = params;
}
