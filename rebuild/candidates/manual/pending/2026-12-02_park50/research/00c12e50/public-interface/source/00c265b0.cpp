#define FABLE_RETAIL_CSCRIPTHOST_STREAMED_BANK
// CPooledResource::Release -- unregister an active request and free its handle.
// Leaf: ?Release@CPooledResource@@QAEXPAUCSoundEventManager@@@Z
#define FABLE_RETAIL_CPOOLEDRESOURCE_DEACTIVATE
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#include "libpk/CPooledResource.h"
#include "libpk/CSoundEventManager.h"

#pragma auto_inline(off)
long CPooledResource::IsActive()
{
    return m_state == 1;
}
#pragma auto_inline(on)

void CPooledResource::Release(CSoundEventManager* manager)
{
    if (IsActive())
        Deactivate(manager);
    const long handle = m_handle;
    if (handle >= 0)
        manager->m_events.Pool.Free(handle);
}
