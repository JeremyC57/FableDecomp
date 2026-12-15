// Leaf: ?SetDisplacementMonochromeEffectColour@CEnvironmentSpellEffectInterface@@QAEXABVCRGBFloatColour@@_N@Z
// CEnvironmentSpellEffectInterface::SetDisplacementMonochromeEffectColour(const CRGBFloatColour& colour, bool interpolate) -- copy the record into the current slot and, unless interpolating, into the
// PrevFrame slot too (so the render-frame interpolation starts from it).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00884F90, 71 bytes, `ret 8`. Name: Ego_r.pdb 0x008C49F0 / FableWin.pdb 0x02A57040 (Environment_Spell_Effect_Interface.obj).
// Layout: engine/CEnvironmentSpellEffectInterface.h: DisplacementParams.MonochromeEffectColour +0x54, PrevFrameDisplacementParams +0xD4 (16 bytes). Callee: none. Caller: CEnvironmentSpellEffectInterpolator::FrameUpdate 0x006B8640.
// PLAN3 G07: was ?SetDisplacementMonochromeEffectColour@CEnvironmentSpellEffectInterface@@QAEXABUSColourF_00884f90@@_N@Z on a local
//   SColourF_00884f90 / padded interface model; the PDB parameter is CRGBFloatColour (class key V).
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_SETTERS
#include "engine/CEnvironmentSpellEffectInterface.h"

void CEnvironmentSpellEffectInterface::SetDisplacementMonochromeEffectColour(const CRGBFloatColour& colour, bool interpolate)
{
    DisplacementParams.MonochromeEffectColour = colour;
    if (!interpolate)
        PrevFrameDisplacementParams.MonochromeEffectColour = colour;
}
