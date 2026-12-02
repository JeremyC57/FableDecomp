// CPooledResource::Activate
// Leaf: ?Activate@CPooledResource@@QAEXPAUCSoundEventManager@@@Z
// The request publishes the active state before registering itself in the manager event set.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#include "libpk/CSoundEventManager.h"
#include "libpk/CPooledResource.h"

void CPooledResource::Activate(CSoundEventManager* manager)
{
    m_state = 1;
    manager->m_events.Add(this);
}
