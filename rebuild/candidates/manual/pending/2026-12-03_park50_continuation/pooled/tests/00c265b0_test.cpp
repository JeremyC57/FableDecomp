// Behaviour test for 0x00C265B0 CPooledResource::Release (R-WFM4-1). The test links the row object (the header only declares Release;
// the row also defines IsActive 0x00C265A0) on the row's headers and opt-ins. Deactivate 0x00C26580 and the pool's Free 0x00C28690 are
// instrumented here; the resource and the manager live in raw storage.
// Checks: an active resource (state 1) is deactivated once with the manager before its handle is freed from the manager's pool at
// +0x360; an inactive one is not deactivated; a negative handle frees nothing, handle 0 is freed.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CPOOLEDRESOURCE_DEACTIVATE
#define FABLE_RETAIL_CPOOLEDRESOURCE_ISACTIVE_P50
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREE_P50
#include "libpk/CPooledResource.h"
#include "libpk/CSoundEventManager.h"

static int g_deactivations, g_frees, g_order;
static long g_lastHandle;
static const void* g_deactivateManager;
static const void* g_freePool;
void CPooledResource::Deactivate(CSoundEventManager* manager)
{
    ++g_deactivations; g_deactivateManager = manager; m_state = 2; g_order = g_frees;
}
void CHandleBasedMemoryPool_012b4098::Free(long handle) { ++g_frees; g_lastHandle = handle; g_freePool = this; }

int main(void)
{
    static double resourceStorage[0x78 / sizeof(double) + 1];
    static double managerStorage[sizeof(CSoundEventManager) / sizeof(double) + 1];
    CPooledResource* r = (CPooledResource*)resourceStorage;
    CSoundEventManager* m = (CSoundEventManager*)managerStorage;
    const unsigned char* pool = (const unsigned char*)m + 0x360;
    int bad = 0;
    r->m_handle = 6; r->m_state = 1;
    r->Release(m);
    bad |= g_deactivations != 1 || g_deactivateManager != m || g_order != 0 || r->m_state != 2;
    bad |= g_frees != 1 || g_lastHandle != 6 || g_freePool != pool;
    r->m_handle = -1; r->m_state = 2;
    r->Release(m);
    bad |= g_deactivations != 1 || g_frees != 1;
    r->m_handle = 0; r->m_state = 0;
    r->Release(m);
    bad |= g_deactivations != 1 || g_frees != 2 || g_lastHandle != 0;
    if (bad) { printf("00c265b0_TEST FAIL\n"); return 1; }
    printf("00c265b0_TEST PASS\n");
    return 0;
}
