// CEnvironmentSpellEffectInterface::GetRenderFrameInterpolatedRadialBlurParameters(float frame_fraction) -- the radial-blur draw parameters for the render frame: the previous frame's blur and position records interpolated towards the current ones by frame_fraction
// Leaf: ?GetRenderFrameInterpolatedRadialBlurParameters@CEnvironmentSpellEffectInterface@@QAE?AUCIDrawEnvironmentRadialBlurParameters@@M@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008857E0, length 279 bytes, `ret 8` (hidden result pointer + frame_fraction).
// Identity: Ego_r.pdb 0x008C52B0 / FableWin.pdb 0x02A575D0 (the self); called from CEnvironment::RenderUpdate (0x006B483C, on the
//   interface pointer at +0x1960). The catalog / manifest label "SetAsAlliedWithFaction" was propagated (PLAN3 S2_RBP renames the row).
// Callees: the static __fastcall CEnvironmentSpellEffectInterface::InterpolateRadialBlurParams @ 0x008854A0 (from = PrevFrameRadialBlurParams
//   +0x84, to = RadialBlurParams +0x04) and InterpolateRadialBlurPositionParams @ 0x00885680 (PrevFrameRadialBlurPositionParams +0xB4,
//   RadialBlurPositionParams +0x34), each with its hidden result pointer in ecx and `from` in edx; then the out-of-line copy constructor
//   CIDrawEnvironmentRadialBlurParameters(const CIDrawEnvironmentRadialBlurParameters&) @ 0x00885A80 into the caller's buffer.
// Shape: the two results are named copy-initialised locals; the draw struct is a named local (the PDB's empty default constructor)
//   filled member by member, and `return result;` calls the user copy constructor (VC7.1 has no NRVO).
// Name fix (PLAN3 S2_RBP): the callees were row-local global stand-ins (?InterpolateRadialBlurParams@..@@SI?AUCBlurParams@@MABU2@0@Z and
//   the CBlurPositionParams twin); they now take the PDB nested records CEnvironmentSpellEffectInterface::CRadialBlurParams /
//   CRadialBlurPositionParams of engine/CEnvironmentSpellEffectInterface.h (opt-ins RADIALBLUR_CTORS, RADIALBLUR_INTERPOLATE, RENDERFRAME)
//   and the shared draw struct of engine/CIDrawEnvironmentScreenEffectParams.h (opt-in CIDRAWENVIRONMENTRADIALBLURPARAMETERS_CTORS).
#define FABLE_RETAIL_CIDRAWENVIRONMENTRADIALBLURPARAMETERS_CTORS
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_RADIALBLUR_CTORS
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_RADIALBLUR_INTERPOLATE
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_RENDERFRAME
#include "engine/CEnvironmentSpellEffectInterface.h"

CIDrawEnvironmentRadialBlurParameters CEnvironmentSpellEffectInterface::GetRenderFrameInterpolatedRadialBlurParameters(float frame_fraction)
{
    CRadialBlurParams params = InterpolateRadialBlurParams(frame_fraction, PrevFrameRadialBlurParams, RadialBlurParams);
    CRadialBlurPositionParams position = InterpolateRadialBlurPositionParams(frame_fraction, PrevFrameRadialBlurPositionParams, RadialBlurPositionParams);
    CIDrawEnvironmentRadialBlurParameters result;
    result.Fade = params.Fade;
    result.Length = params.Length;
    result.Range = params.Range;
    result.Twist = params.Twist;
    result.IntensityColour = params.IntensityColour;
    result.ThresholdColour = params.ThresholdColour;
    result.AreaCenter = position.AreaCenter;
    result.BlurCenter = position.BlurCenter;
    result.AreaTrackPos = position.AreaTrackPos;
    result.BlurTrackPos = position.BlurTrackPos;
    return result;
}
