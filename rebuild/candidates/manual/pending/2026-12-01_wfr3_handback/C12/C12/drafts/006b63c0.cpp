// CEnvironment::CEnvironmentGameTickState::operator=(const CEnvironmentGameTickState&) -- copies the six blended themes and the wind / light state.
// Leaf: ??4CEnvironmentGameTickState@CEnvironment@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B63C0, length 317; manifest CEnvironmentThemeDef is wrong.
// Name: Ego_r.pdb ??4CEnvironmentGameTickState@CEnvironment@@QAEAAV01@ABV01@@Z (the nested class; engine/CEnvironment.h declares it out of
//   line under FABLE_RETAIL_CENVIRONMENT_TICKSTATES). The themes are assigned through
//   ??4CBlendedEnvironmentTheme@NEnvironmentInternal@@QAEAAV01@ABV01@@Z @ 0x006B5DF0 (engine/CBlendedEnvironmentTheme.h,
//   FABLE_RETAIL_CBLENDEDENVIRONMENTTHEME_ASSIGN).
// wfr3 C12 (2026-12-02): ported off the row-local CEnvironmentGameTickState / CBlendedEnvironmentTheme / CThemeVector models onto
//   engine/CEnvironment.h (Ego_r layout, pack 1: OldWindDirection +0xc0d) and engine/CBlendedEnvironmentTheme.h (sizeof 500); the
//   member-wise body is the implicit assignment written out, since the header declares the operator.
#include "fable_compiler.h"
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CENVIRONMENT
#define FABLE_RETAIL_CENVIRONMENT_TICKSTATES
#define FABLE_RETAIL_CENVIRONMENT_SPELLEFFECTINTERFACE
#define FABLE_RETAIL_CENVIRONMENT_VIRTUALS
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CIDRAWENVIRONMENTPARAMS_SCREENEFFECTS
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CBLENDEDENVIRONMENTTHEME_ASSIGN
#include "rebuild_abi.h"
#include "engine/C3DVector.h"
#include "engine/CMatrix3x4.h"
#include "engine/CEnvironment.h"

CEnvironment::CEnvironmentGameTickState& CEnvironment::CEnvironmentGameTickState::operator=(const CEnvironmentGameTickState& other)
{
    for (int i = 0; i < 6; ++i)
        BlendedTheme[i] = other.BlendedTheme[i];
    Time = other.Time;
    WindSpeed = other.WindSpeed;
    WindDirection = other.WindDirection;
    ThemeWindSpeed = other.ThemeWindSpeed;
    ThemeWindDirection = other.ThemeWindDirection;
    SunVector = other.SunVector;
    MoonVector = other.MoonVector;
    DiffuseVector = other.DiffuseVector;
    ShadowVector = other.ShadowVector;
    OverrideWindDirection = other.OverrideWindDirection;
    OldWindDirection = other.OldWindDirection;
    OldWindSpeed = other.OldWindSpeed;
    return *this;
}
