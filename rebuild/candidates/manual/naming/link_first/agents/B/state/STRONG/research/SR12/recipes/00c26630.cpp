// Leaf: ?EventRelease@CPooledResource@@UAEXPAUCSoundEventManager@@@Z
#define FABLE_RETAIL_CPOOLEDRESOURCE_DEACTIVATE
#define FABLE_RETAIL_CPOOLEDRESOURCE_ISACTIVE_P50
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREE_P50
#include "libpk/CPooledResource.h"
#include "libpk/CSoundEventManager.h"

#pragma auto_inline(off)
long CPooledResource::IsActive()                                       // 0x00C265A0
{
    return m_state == 1;
}
void CPooledResource::Release(CSoundEventManager* manager)             // 0x00C265B0
{
    if (IsActive())
        Deactivate(manager);
    long handle = m_handle;
    if (handle >= 0)
        manager->m_pool.Free(handle);
}
void CPooledResource::EventStop(CSoundEventManager* manager)           // 0x00C265E0, slot 1 of 0x012B3FDC
{
    if (IsActive())
        Deactivate(manager);
}
void CPooledResource::EventRelease(CSoundEventManager* manager)        // 0x00C26630, slot 4 of 0x012B3FDC
{
    if (IsActive())
        Deactivate(manager);
}
