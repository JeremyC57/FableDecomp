// CStreamBuffer::AddUsers(CSoundEventManager* manager, long users) -- move the buffer to the manager's busy queue: off the busy queue (state 2) or off the idle queue with its pool block re-locked (state 3), add the users, queue it busy
// Leaf: ?AddUsers@CStreamBuffer@@QAEXPAUCSoundEventManager@@J@Z
// Vendor naming wave V1 (one address, one name): 0x00C283C0 ?Lock@PKCHandleBasedMemoryPool@@QAEXJ@Z (was ?Lock@CHandleBasedMemoryPool@@QAEXJ@Z)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C26410, 101 bytes (`ret 8`). Descriptive names (no PDB covers the libpk audio
//   library): the manifest's "CTCInventoryItem_SetEquipped" is propagated. Callers: functions of CSoundEvent
//   0x00C209A9, 0x00C20AB5, 0x00C20D90, 0x00C20DDA (`item->m_pBuffer->AddUsers(manager, item->m_users)`).
// Callees: the manager's busy (+0x2E4) / idle (+0x2B4) queues Remove (slot 8) / Add (slot 9),
//   PKCHandleBasedMemoryPool::Lock @ 0x00C283C0 on the manager's pool (+0x360).
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#include "libpk/CAudioFormat.h"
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
#include "libpk/CSoundEventGroup.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/CStreamBuffer.h"

void CStreamBuffer::AddUsers(CSoundEventManager* manager, long users)
{
    if (m_state == 2)
        manager->m_events.BusyBuffers.Remove(this);
    else if (m_state == 3) {
        manager->m_events.IdleBuffers.Remove(this);
        manager->m_events.Pool.Lock(m_handle);
    }
    m_users += users;
    manager->m_events.BusyBuffers.Add(this);
    m_state = 2;
}
