// CCoda3DSource::SetEnvFxParams(const _C3DSOURCEENVFX&) -- copy each environment effect parameter that changed into the source and raise the matching commit bits (0x1000000 for most, 0x400000 / 0x1400000 for obstruction / occlusion)
// Leaf: ?SetEnvFxParams@CCoda3DSource@@QAEXABU_C3DSOURCEENVFX@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C41E40, 368 bytes. `ret 4`, no callees.
// Name: GameCODA SDK 2.10 CODAApi.lib Coda3DSource.obj. Caller: 0x00C4EA30, which passes the EAX buffer properties of a source.
// Shape: every field is copied through a block-scoped local of its own type, `{ T v = params.f; if (m_EnvFx.f != v) { m_EnvFx.f = v; m_ffCommit |= bit; } }`.
// The float local is what lets VC7.1 hoist the flag load above the x87 store (`mov eax,[flags] ; fstp member ; or eax,bit`);
// an inline template setter (by value or const&), a float overload or a direct `if (m != p.F)` all store the float first.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODA3DSOURCE_SETENVFXPARAMS
#include "engine/CCoda3DSource.h"

void CCoda3DSource::SetEnvFxParams(const _C3DSOURCEENVFX& params)
{
    { int v = params.iEnvironment; if (m_EnvFx.iEnvironment != v) { m_EnvFx.iEnvironment = v; m_ffCommit |= 0x1000000; } }
    { int v = params.iEnvironmentHF; if (m_EnvFx.iEnvironmentHF != v) { m_EnvFx.iEnvironmentHF = v; m_ffCommit |= 0x1000000; } }
    { int v = params.iObstruction; if (m_EnvFx.iObstruction != v) { m_EnvFx.iObstruction = v; m_ffCommit |= 0x400000; } }
    { float v = params.fObstructionLFRatio; if (m_EnvFx.fObstructionLFRatio != v) { m_EnvFx.fObstructionLFRatio = v; m_ffCommit |= 0x400000; } }
    { int v = params.iOcclusion; if (m_EnvFx.iOcclusion != v) { m_EnvFx.iOcclusion = v; m_ffCommit |= 0x1400000; } }
    { float v = params.fOcclusionLFRatio; if (m_EnvFx.fOcclusionLFRatio != v) { m_EnvFx.fOcclusionLFRatio = v; m_ffCommit |= 0x1400000; } }
    { int v = params.iExclusion; if (m_EnvFx.iExclusion != v) { m_EnvFx.iExclusion = v; m_ffCommit |= 0x1000000; } }
    { float v = params.fExclusionLFRatio; if (m_EnvFx.fExclusionLFRatio != v) { m_EnvFx.fExclusionLFRatio = v; m_ffCommit |= 0x1000000; } }
    { float v = params.fRolloffFactor; if (m_EnvFx.fRolloffFactor != v) { m_EnvFx.fRolloffFactor = v; m_ffCommit |= 0x1000000; } }
    { float v = params.fAirAbsorptionFactor; if (m_EnvFx.fAirAbsorptionFactor != v) { m_EnvFx.fAirAbsorptionFactor = v; m_ffCommit |= 0x1000000; } }
}
