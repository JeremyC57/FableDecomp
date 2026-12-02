// Leaf: ?SetCODAListenerProperty@CCodaEAX@@AAEHPAX@Z
// SDK CODAApi/Dbg identifies this method. TLC writes a full integer 0/1 on return.
#define FABLE_RETAIL_EAX30_LISTENER_ORIGINAL_TAG
#define FABLE_RETAIL_CCODAEAX_DISPATCH
#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#include "engine/CCodaEAX.h"

#define EAX_CLAMP_SET(dst, value, lo, hi) if ((value) <= (hi) && (value) >= (lo)) (dst) = (value); else (dst) = (value) > (hi) ? (hi) : (lo)

int CCodaEAX::SetCODAListenerProperty(void* input)
{
    EAX30LISTENERPROPERTIES* properties = static_cast<EAX30LISTENERPROPERTIES*>(input);
    CVECTOR zero = { 0.0f, 0.0f, 0.0f };
    int result = 0;
    if (properties && m_pEnvFX) {
        m_EnvState.vReflectionsPan = zero;
        m_EnvState.vReverbPan = zero;
        EAX_CLAMP_SET(m_EnvState.iLevel, properties->lRoom, -10000, 0);
        EAX_CLAMP_SET(m_EnvState.iLevelHF, properties->lRoomHF, -10000, 0);
        EAX_CLAMP_SET(m_EnvState.fDecayTime, properties->flDecayTime, 0.1f, 20.0f);
        EAX_CLAMP_SET(m_EnvState.fDecayHFRatio, properties->flDecayHFRatio, 0.1f, 2.0f);
        EAX_CLAMP_SET(m_EnvState.iReflections, properties->lReflections, -10000, 1000);
        EAX_CLAMP_SET(m_EnvState.fReflectionsDelay, properties->flReflectionsDelay, 0.0f, 0.3f);
        EAX_CLAMP_SET(m_EnvState.iReverb, properties->lReverb, -10000, 2000);
        EAX_CLAMP_SET(m_EnvState.fReverbDelay, properties->flReverbDelay, 0.0f, 0.1f);
        EAX_CLAMP_SET(m_EnvState.fSize, properties->flEnvironmentSize, 0.1f, 100.0f);
        EAX_CLAMP_SET(m_EnvState.fDiffusion, properties->flEnvironmentDiffusion, 0.0f, 1.0f);
        EAX_CLAMP_SET(m_EnvState.fRolloff, properties->flRoomRolloffFactor, 0.0f, 10.0f);
        m_EnvState.iAirAbsorptionHF = properties->flAirAbsorptionHF <= 0.0f && properties->flAirAbsorptionHF >= -100.0f
                                          ? (long)properties->flAirAbsorptionHF
                                          : properties->flAirAbsorptionHF > 0.0f ? 0 : -100;
        m_pEnvFX->SetParams(m_EnvState);
        m_pEnvFX->Commit();
        result = 1;
    }
    return result;
}
