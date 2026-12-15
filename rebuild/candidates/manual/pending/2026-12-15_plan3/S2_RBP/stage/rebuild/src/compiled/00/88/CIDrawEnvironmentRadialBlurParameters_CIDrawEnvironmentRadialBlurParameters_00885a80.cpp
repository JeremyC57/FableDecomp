// CIDrawEnvironmentRadialBlurParameters::CIDrawEnvironmentRadialBlurParameters(const CIDrawEnvironmentRadialBlurParameters& other) -- memberwise copy of the radial-blur draw parameters (two centres, two colours, four scalars, two track modes)
// Leaf: ??0CIDrawEnvironmentRadialBlurParameters@@QAE@ABU0@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00885A80, length 139 bytes, `ret 4`, returns `this`.
// Label: the catalog's CPreTransposedBoneMatrix::Set is propagated. The only caller (0x008858E5) builds its by-value
// result in the hidden return slot with this function, right after interpolating the CRadialBlurPositionParams of
// CEnvironmentSpellEffectInterface; the 0x50-byte layout is Ego_r.pdb CIDrawEnvironmentRadialBlurParameters.
// Layout: BlurCenter +0x00, AreaCenter +0x0c (C3DVector), ThresholdColour +0x18, IntensityColour +0x28
// (CRGBFloatColour), Length/Fade/Range/Twist +0x38..+0x44, BlurTrackPos +0x48, AreaTrackPos +0x4c.
// Shape: an out-of-line memberwise copy constructor. C3DVector has a memberwise USER copy constructor (its three
// words copy straight from the source); CRGBFloatColour copies IMPLICITLY, which VC forms through re-based address
// registers (`lea edx,[ecx+18h] ; lea esi,[eax+18h]`). The scalars are plain dword moves.
// Header port (PLAN3 S2_RBP): the row-local CRGBFloatColour / enum / struct models go; the draw struct and its special members come
//   from engine/CIDrawEnvironmentScreenEffectParams.h (opt-in CIDRAWENVIRONMENTRADIALBLURPARAMETERS_CTORS: FableWin.pdb
//   ??0CIDrawEnvironmentRadialBlurParameters@@QAE@ABU0@@Z 0x02A57720, this row).
#define FABLE_RETAIL_CIDRAWENVIRONMENTRADIALBLURPARAMETERS_CTORS
#include "engine/CIDrawEnvironmentScreenEffectParams.h"

CIDrawEnvironmentRadialBlurParameters::CIDrawEnvironmentRadialBlurParameters(const CIDrawEnvironmentRadialBlurParameters& other)
    : BlurCenter(other.BlurCenter)
    , AreaCenter(other.AreaCenter)
    , ThresholdColour(other.ThresholdColour)
    , IntensityColour(other.IntensityColour)
    , Length(other.Length)
    , Fade(other.Fade)
    , Range(other.Range)
    , Twist(other.Twist)
    , BlurTrackPos(other.BlurTrackPos)
    , AreaTrackPos(other.AreaTrackPos)
{
}