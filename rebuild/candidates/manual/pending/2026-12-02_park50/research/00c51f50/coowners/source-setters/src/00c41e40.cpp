// Leaf: ?SetEnvFxParams@CCoda3DSource@@QAEXABU_C3DSOURCEENVFX@@@Z
#define FABLE_RETAIL_CCODAEAX_DISPATCH
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#include "engine/CCoda3DSource.h"

void CCoda3DSource::SetEnvFxParams(const _C3DSOURCEENVFX& params)
{
    {
        int value = params.iEnvironment;
        if (m_EnvFx.iEnvironment != value) {
            m_EnvFx.iEnvironment = value;
            m_ffCommit |= 0x1000000;
        }
    }
    {
        int value = params.iEnvironmentHF;
        if (m_EnvFx.iEnvironmentHF != value) {
            m_EnvFx.iEnvironmentHF = value;
            m_ffCommit |= 0x1000000;
        }
    }
    {
        int value = params.iObstruction;
        if (m_EnvFx.iObstruction != value) {
            m_EnvFx.iObstruction = value;
            m_ffCommit |= 0x400000;
        }
    }
    {
        float value = params.fObstructionLFRatio;
        if (m_EnvFx.fObstructionLFRatio != value) {
            m_EnvFx.fObstructionLFRatio = value;
            m_ffCommit |= 0x400000;
        }
    }
    {
        int value = params.iOcclusion;
        if (m_EnvFx.iOcclusion != value) {
            m_EnvFx.iOcclusion = value;
            m_ffCommit |= 0x1400000;
        }
    }
    {
        float value = params.fOcclusionLFRatio;
        if (m_EnvFx.fOcclusionLFRatio != value) {
            m_EnvFx.fOcclusionLFRatio = value;
            m_ffCommit |= 0x1400000;
        }
    }
    {
        int value = params.iExclusion;
        if (m_EnvFx.iExclusion != value) {
            m_EnvFx.iExclusion = value;
            m_ffCommit |= 0x1000000;
        }
    }
    {
        float value = params.fExclusionLFRatio;
        if (m_EnvFx.fExclusionLFRatio != value) {
            m_EnvFx.fExclusionLFRatio = value;
            m_ffCommit |= 0x1000000;
        }
    }
    {
        float value = params.fRolloffFactor;
        if (m_EnvFx.fRolloffFactor != value) {
            m_EnvFx.fRolloffFactor = value;
            m_ffCommit |= 0x1000000;
        }
    }
    {
        float value = params.fAirAbsorptionFactor;
        if (m_EnvFx.fAirAbsorptionFactor != value) {
            m_EnvFx.fAirAbsorptionFactor = value;
            m_ffCommit |= 0x1000000;
        }
    }
}
