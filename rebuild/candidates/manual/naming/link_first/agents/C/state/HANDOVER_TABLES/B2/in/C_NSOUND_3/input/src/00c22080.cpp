// CPanelFailedAllocationHandler::HandleFailedAllocation(long size) -- the event manager's pool ran out of memory: evict one stream buffer (the first idle one, else the first busy one unless it still covers the handler's key), detach it from the manager, release it and delete it; returns 1 when a buffer was evicted, else 0
// Leaf: ?HandleFailedAllocation@CPanelFailedAllocationHandler@@UAEHJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C22080, 120 bytes (`ret 4`, the size argument is unused). Descriptive names
//   (no PDB covers this middleware library): the manifest's "CTCHero_Respawn" is propagated. The function is slot 1
//   of vtable 0x012B3850 (slot 0 the deleting destructor 0x00C22E30), whose two-argument constructor 0x00C22060
//   stores the event manager at +4 and a key at +8; CSoundEventSet::AllocateHandle 0x00C22100 builds one on the stack and hangs it in
//   the pool's failure-handler slot around the pool allocation, so this is the pool's CFailedAllocationHandler.
// Callees: the manager's buffer queues at +0x2B4 and +0x2E4 (virtual slot 11, +0x2C: first entry or null),
//   CStreamBuffer::Covers @ 0x00C26280 (`m_users >= key`), CSoundEventManager::DetachBuffer @ 0x00C12270,
//   CStreamBuffer::Release @ 0x00C26390, ~CStreamBuffer @ 0x00C26400 (an empty out-of-line body), operator delete
//   (MSVCR71 import thunk 0x00BFE9BC).
// Shape: the result is a full-register long (`mov eax,1` / `xor eax,eax`); the busy queue is only tried when the idle
//   queue is empty and its buffer is rejected when Covers() says so. `delete` keeps its null test and calls the
//   out-of-line destructor before operator delete.
// Retry pass 3: a rejected busy buffer is nulled (`if (buffer && buffer->Covers(m_key)) buffer = 0;`) and ONE
//   `if (buffer) { evict; return 1; } return 0;` follows: VC7.1 threads both failure paths straight to the trailing
//   `xor eax,eax` exit after the success epilogue, as retail (every early-return / `||` spelling put the zero exit
//   inline after the Covers() test).
#define FABLE_RETAIL_HANDLE_POOL_LIFETIME_PASS33
#define FABLE_RETAIL_LIBPK_PANEL_FAILURE_HANDLER
#include "libpk/PKCHandleBasedMemoryPool.h"
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG
#define FABLE_RETAIL_STATE_OWNER_PASS33
#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_RETRY_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#define FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
#define FABLE_RETAIL_EVENT_RESUME_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_PASSES
#define FABLE_RETAIL_LIBPK_STREAM_BUFFER_COVERS
#include "libpk/CAudioFormat.h"
#include "libpk/CStreamBuffer.h"
#include "libpk/CSoundEventGroup.h"
#include "libpk/CSoundEventManager.h"

int CPanelFailedAllocationHandler::HandleFailedAllocation(long)
{
    CStreamBuffer* buffer = ((CSoundEventManager*)m_pManager)->m_events.IdleBuffers.GetFirst();
    if (!buffer) {
        buffer = ((CSoundEventManager*)m_pManager)->m_events.BusyBuffers.GetFirst();
        if (buffer && buffer->Covers(m_key))
            buffer = 0;
    }
    if (buffer) {
        ((CSoundEventManager*)m_pManager)->DetachBuffer(buffer);
        buffer->Release((CSoundEventManager*)m_pManager);
        delete buffer;
        return 1;
    }
    return 0;
}
