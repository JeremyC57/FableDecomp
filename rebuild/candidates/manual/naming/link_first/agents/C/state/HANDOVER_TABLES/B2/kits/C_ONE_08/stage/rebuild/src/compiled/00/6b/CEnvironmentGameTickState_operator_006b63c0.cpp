// CEnvironment::CEnvironmentGameTickState::operator=(const CEnvironmentGameTickState&)
// Leaf: ??4CEnvironmentGameTickState@CEnvironment@@QAEAAV01@ABV01@@Z
// Retail006b63c0 length317; manifest CEnvironmentThemeDef is wrong.
// PDB CEnvironmentGameTickState layout establishes all field names; donor blended theme524
// shrinks to500 natively because its six vector descriptors use12 vs16bytes.
// PDB explicitly puts OldWindDirection at unaligned+0xc9d (native+0xc0d), so vector
// alignment1 is real layout evidence, not a hidden offset adjustment.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B63C0.
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CENVIRONMENT
#define FABLE_RETAIL_CENVIRONMENT_TICKSTATES
#define FABLE_RETAIL_CIDRAWENVIRONMENTPARAMS_SCREENEFFECTS
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/CEnvironment.h"

// The assignment is compiler-generated in the PDBs (no source lines): inline here, written out for the use below.
inline CEnvironment::CEnvironmentGameTickState& CEnvironment::CEnvironmentGameTickState::operator=(const CEnvironmentGameTickState& other)
{
    for (long i = 0; i < 6; ++i)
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
void AssignEnvironmentState(CEnvironment::CEnvironmentGameTickState& a, const CEnvironment::CEnvironmentGameTickState& b) { a = b; }
