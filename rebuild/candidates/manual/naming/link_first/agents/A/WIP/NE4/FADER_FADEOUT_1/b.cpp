#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_REVERB
#define FABLE_RETAIL_CFADER_FADEOUT
#include "libpk/CSoundEventManager.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;        // 0x0143BB14

bool CSoundEventManager::SetReverbParameters(const LHA::CReverbParameters& parameters)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    ReverbParameters = parameters;
    ReverbParametersChanged = true;
    m_fader.FadeOut();
    return true;
}
