// CSoundEventManager::StartEvent -- start the driver's sample under the shared audio lock.
// Leaf: ?StartEvent@CSoundEventManager@@QAEPAUCSoundEvent@@PAUCDriver@@JPBUCPKVoiceParams@@PAJ@Z
// Flags: /EHsc
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#include "libpk/CDriver.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_settingsLock;

CSoundEvent* CSoundEventManager::StartEvent(CDriver* driver, long flags, const CPKVoiceParams* voice, long* eventId)
{
    PKCProtectionInstance lock(&g_settingsLock);
    return StartEvent(driver->m_sample, &driver->m_params, flags, driver, voice, eventId);
}
