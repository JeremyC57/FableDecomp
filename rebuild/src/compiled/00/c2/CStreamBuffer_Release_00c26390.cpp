// CStreamBuffer::Release(CPanel* panel) -- take the buffer off the panel's loading queue (state 1) or idle + cached queues (state 3), free its pool block, and drop the sample reference
// Vendor naming wave V1 (one address, one name): 0x00C28690 ?Free@PKCHandleBasedMemoryPool@@QAEXJ@Z (was ?Free@CHandleBasedMemoryPool@@QAEXJ@Z)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C26390, 110 bytes (`ret 4`). Descriptive names (no PDB covers the libpk audio
//   library): the manifest's "ParticleEffect_Release" is propagated. Callers: 0x00C121E7, 0x00C2196E, the panel's
//   allocation-failure handler 0x00C220CE, 0x00C26963, 0x00C26E4D.
// Callees: the panel's queues Remove (slot 8): loading +0x314, idle +0x2B4, cached +0x284;
//   PKCHandleBasedMemoryPool::Free @ 0x00C28690 on the panel's pool (+0x360); CSample::Release @ 0x00C1EA40.
// Shape: the two state arms end in the same `Remove(this) ; m_state = 0` tail, which VC7.1 cross-jumps (the state-1
//   arm loads the queue into ecx and jumps into the state-3 arm's last call).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c26390 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Release@CStreamBuffer@@QAEXPAUCSoundEventManager@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk stream buffer state. See PROOF.md.
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREE_P50
#define FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#define FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
#define FABLE_RETAIL_EVENT_RESUME_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundEventGroup.h"
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#include "libpk/CSoundEventManager.h"
FABLE_STATIC_ASSERT(offsetof(CSoundEventManager,m_events)==0x2c);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,WaitingForData)==0x108);
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include "libpk/CCustomDriver.h"
#include "libpk/CStreamBuffer.h"
FABLE_STATIC_ASSERT(offsetof(CStreamCompletionHandler,Owner)==4);
FABLE_STATIC_ASSERT(offsetof(CStreamBuffer,LoadSuccess)==0x16);
FABLE_STATIC_ASSERT(offsetof(CSample,m_state)==0x1c);
FABLE_STATIC_ASSERT(offsetof(CStreamBuffer,m_state)==0x14);
FABLE_STATIC_ASSERT(offsetof(CStreamBuffer,m_format)==0x18);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,CachedBuffers)==0x258);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,LoadingBuffers)==0x2e8);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,UseStamp)==0x330);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,Pool)==0x334);

void CStreamBuffer::Release(CSoundEventManager* manager)
{
    if (m_state == 1) {
        manager->m_events.LoadingBuffers.Remove(this);
        m_state = 0;
    } else if (m_state == 3) {
        manager->m_events.IdleBuffers.Remove(this);
        manager->m_events.CachedBuffers.Remove(this);
        m_state = 0;
    }
    manager->m_events.Pool.Free(m_handle);
    m_handle = -1;
    m_dataSize = 0;
    if (m_pSample)
        m_pSample->Release();
    m_pSample = 0;
}
