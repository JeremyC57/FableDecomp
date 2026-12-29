// CStreamBuffer::RemoveUsers(CSoundEventManager* manager, long users) -- take the buffer off the busy queue and drop the users; requeue it busy while users remain, else unlock its pool block, stamp it and queue it idle
// Leaf: ?RemoveUsers@CStreamBuffer@@QAEXPAUCSoundEventManager@@J@Z
// Vendor naming wave V1 (one address, one name): 0x00C283E0 ?Unlock@PKCHandleBasedMemoryPool@@QAEXJ@Z (was ?Unlock@CHandleBasedMemoryPool@@QAEXJ@Z)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C26480, 122 bytes (`ret 8`). Descriptive names (no PDB covers the libpk audio
//   library): the manifest's "CTCInventoryItem_SetUnequipped" is propagated. Callers: functions of CSoundEvent
//   0x00C209DD, 0x00C20B8B, 0x00C20D14, 0x00C20D54.
// Callees: the manager's busy (+0x2E4, kept in ebx) / idle (+0x2B4) queues Remove (slot 8) / Add (slot 9),
//   PKCHandleBasedMemoryPool::Unlock @ 0x00C283E0 on the manager's pool (+0x360).
// Shape: the stamp is read twice (`m_lastUse = manager->m_useStamp; ++manager->m_useStamp;`: the store through this may
//   alias the manager), and the users-left arm is the fall-through with its own epilogue.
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

void CStreamBuffer::RemoveUsers(CSoundEventManager* manager, long users)
{
    manager->m_events.BusyBuffers.Remove(this);
    m_users -= users;
    if (m_users != 0) {
        manager->m_events.BusyBuffers.Add(this);
        m_state = 2;
    } else {
        manager->m_events.Pool.Unlock(m_handle);
        m_lastUse = manager->m_events.UseStamp;
        ++manager->m_events.UseStamp;
        manager->m_events.IdleBuffers.Add(this);
        m_state = 3;
    }
}
