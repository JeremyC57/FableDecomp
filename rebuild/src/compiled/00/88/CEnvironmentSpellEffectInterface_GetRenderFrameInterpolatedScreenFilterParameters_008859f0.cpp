// CEnvironmentSpellEffectInterface::GetRenderFrameInterpolatedScreenFilterParameters(float frame_fraction) -- the screen-filter parameters for the render frame: the previous frame's filter interpolated towards the current one by frame_fraction
// Leaf: ?GetRenderFrameInterpolatedScreenFilterParameters@CEnvironmentSpellEffectInterface@@QAE?AUCIDrawEnvironmentScreenFilterParameters@@M@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008859F0, length 119 bytes.
// Callees: CEnvironmentSpellEffectInterface::CScreenFilterParams::LerpTo(const CScreenFilterParams& to, float t) @ 0x00882FE0 (thiscall on PrevFrameScreenFilterParams, hidden
// result pointer; it clamps t to [0, 1]; manifest label "InterpolateRadialBlurParams" is propagated).
// Label correction: the manifest's "CEngineInternalPrimitive2DStaticMesh::GetObjectTransform" is a propagated name. The body sits next to
// CEnvironmentSpellEffectInterface::GetRenderFrameInterpolatedDisplacementParameters (0x00885900), is called from CEnvironment::RenderUpdate
// (0x006B4889, on the interface pointer at +0x1960) and reads the PDB CEnvironmentSpellEffectInterface members ScreenFilterParams (+0x64)
// and PrevFrameScreenFilterParams (+0xe4), both CScreenFilterParams (Alpha, Saturation, Contrast, Brightness, Tint = 0x20 bytes).
// Shape: `ret 8` = hidden result + t; the call's result is a named copy-initialised local (RVO into a 0x20-byte frame slot at
// the bottom of the frame), assigned member-wise (user operator=, read from fixed frame offsets) into a second named local,
// which goes to the caller's buffer as an 8-dword `rep movsd` (implicit bitwise copy constructor). Assigning the call result
// directly copies it through the returned pointer in eax instead.
// Name fix (PLAN3 S2_ENV): Ego_r.pdb / FableWin.pdb ?GetRenderFrameInterpolatedScreenFilterParameters@CEnvironmentSpellEffectInterface@@QAE
//   ?AUCIDrawEnvironmentScreenFilterParameters@@M@Z: non-const, returning the draw struct CIDrawEnvironmentScreenFilterParameters
//   (engine/CIDrawEnvironmentScreenEffectParams.h), was a const method returning a row-local CScreenFilterParams. The callee is the
//   nested CEnvironmentSpellEffectInterface::CScreenFilterParams::LerpTo (non-const, both PDBs), was a row-local const Interpolate.
//   Ported onto engine/CEnvironmentSpellEffectInterface.h (existing opt-ins RENDERFRAME, and the screen-filter record of
//   INSERT_FILTER_PASS30 / DELETE_ENTRIES that declares LerpTo); the second named local is the draw struct, filled member by member.
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_INSERT_FILTER_PASS30
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_DELETE_ENTRIES
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_RENDERFRAME
#include "engine/CEnvironmentSpellEffectInterface.h"

CIDrawEnvironmentScreenFilterParameters CEnvironmentSpellEffectInterface::GetRenderFrameInterpolatedScreenFilterParameters(float frame_fraction)
{
    CScreenFilterParams interpolated = PrevFrameScreenFilterParams.LerpTo(ScreenFilterParams, frame_fraction);
    CIDrawEnvironmentScreenFilterParameters params;
    params.Alpha = interpolated.Alpha;
    params.Saturation = interpolated.Saturation;
    params.Contrast = interpolated.Contrast;
    params.Brightness = interpolated.Brightness;
    params.Tint = interpolated.Tint;
    return params;
}
