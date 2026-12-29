// Leaf: ?EnableHRTFHemisphereMirroring@CSoundEventManager@@UAEX_N@Z
// Flags: /O2 /Oy /W3 /EHsc
#define FABLE_RETAIL_POSITIONAL_AUDIO_RESOURCES
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_LISTENER_SPACE_SOURCE_PASS23
#include "libpk/CSoundEventManager.h"
#include "libpk/CAudioResources.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;

void CSoundEventManager::EnableHRTFHemisphereMirroring(bool mode)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    HemisphereMirroringEnabled = mode;
    Resources->UpdateSourcePositions();
}
