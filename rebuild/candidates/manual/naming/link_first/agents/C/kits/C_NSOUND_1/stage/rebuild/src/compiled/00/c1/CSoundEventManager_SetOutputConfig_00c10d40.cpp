// Leaf: ?SetOutputConfig@CSoundEventManager@@UAEHW4EOutputConfigs@CEngine@LHA@@@Z
// Flags: /O2 /Oy /W3 /EHsc
#define FABLE_RETAIL_POSITIONAL_AUDIO_RESOURCES
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_LISTENER_SPACE_SOURCE_PASS23
#include "libpk/CSoundEventManager.h"
#include "libpk/CAudioResources.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;

int CSoundEventManager::SetOutputConfig(LHA::CEngine::EOutputConfigs selection)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    Resources->SetHeadphones(selection == LHA::CEngine::E_OUTPUT_CONFIG_HEADPHONES);
    return 0;
}
