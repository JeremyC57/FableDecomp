// CSoundEventManager::GetEventStatistics(CSoundEventStats* stats) -- under the library's lock, clears the five counters, lets every active event of the pool count itself in by its state, and adds the bytes in use of the sample pool as the sixth word
// Leaf: ?GetEventStatistics@CSoundEventManager@@QAEXPAUCSoundEventStats@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C12300, 165 bytes (`ret 4`), EH frame (the lock).
// Name: descriptive (libpk is in no PDB name set and has no RTTI). Fable.exe has no call of this function and no pointer to it. The object is the event manager:
//   the pool at +0x5C with its count at +0x60 is the one that UpdateItems 0x00C11CB0 and TraceEvents 0x00C12720 walk, and +0x370 is the allocated size of the
//   handle pool at +0x360.
// Callees: PKCProtectionInstance 0x00C0FFC0 / 0x00C0FFE0 over the lock 0x0143BB14, PKCFrallocStatic<CSoundEvent>::Get 0x00C13620, CSoundEvent::IsActive 0x00C20840,
//   CSoundEvent::CountInto 0x00C20F60 (a jump table over the states 2 to 6).
// Shape: the counters are cleared in the order +0x0C, +0x10, +4, +8, 0; the zero register is the loop index too. The size comes through the inline const accessor
//   GetAllocatedSize, which the engine's twin of the pool has in FableWin.pdb and Ego_d.pdb: it lands in ebp as in Fable.exe, a plain read of the member takes eax.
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
#define FABLE_RETAIL_CSOUNDEVENTSET_EVENTPOOL
#define FABLE_RETAIL_CSOUNDEVENT_EVENT_PASSES
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_PASSES
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_POSITION_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_ENGINE_SLOT_NAMES
#define FABLE_RETAIL_LIBPK_POOL_ALLOCATEDSIZE
#include "engine/LHA_CEventPlayOptions.h"
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundEventGroup.h"
#include "libpk/CSoundEventManager.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void CSoundEventManager::GetEventStatistics(CSoundEventStats* stats)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    stats->Physical = 0;
    stats->Virtual = 0;
    stats->WaitingForData = 0;
    stats->WaitingForMemory = 0;
    stats->WaitingForPlayer = 0;
    for (unsigned long i = 0; i < GetNumEvents(); ++i) {
        CSoundEvent* event = GetEvent(i);
        if (event->IsActive())
            event->CountInto(stats);
    }
    stats->Total = m_events.Pool.GetAllocatedSize();
}
