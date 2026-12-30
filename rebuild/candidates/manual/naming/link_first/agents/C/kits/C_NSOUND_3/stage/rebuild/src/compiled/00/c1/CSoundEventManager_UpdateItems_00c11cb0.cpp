// CSoundEventManager::UpdateItems() -- walk the manager's event pool (+0x5c, count +0x60): every active event that is not audible (CSoundEvent::IsPlaying 0x00C20C10) is stopped (CSoundEvent::Stop 0x00C21620)
// Leaf: ?UpdateItems@CSoundEventManager@@QAEXXZ
// Naming (sweep1, 2026-10-25): libpk class set CSoundEventManager (vtable 0x012B2748) / CSoundEventSet (its +0x2C
//   member) / CSoundEvent (0xB4 bytes, vtable 0x012B3674): the describer 0x00C21040 called by TraceEvents/
//   TracePlaybacks prints "EventId(", "Priority=", "State='Waiting for data'" / "Playing using physical player";
//   the older names of the panel came from propagated labels of the interface.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C11CB0, 72 bytes (`ret`). Descriptive names (no PDB covers this library): the
//   manifest's "CTCInventory_ProcessKeyPress" is propagated. Callers: OnKey 0x00C11F00 (in this chunk) and the two
//   lock-guarded refreshers 0x00C12720 / 0x00C127C0, which then walk the same array themselves.
// Callees: PKCFrallocStatic<CSoundEvent>::Get @ 0x00C13620 (bounds-checked; element size 0xB4), CSoundEvent::IsActive
//   @ 0x00C20840, CSoundEvent::IsPlaying @ 0x00C20C10, CSoundEvent::Stop @ 0x00C21620.
// Shape: the count is re-read every pass (`mov eax,[edi+60h] ; inc ebx ; cmp ebx,eax ; jb`), the array address kept
//   in ebp, the event in esi.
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
#include "libpk/CSoundEventGroup.h"
#include "libpk/CSoundEventManager.h"

void CSoundEventManager::UpdateItems()
{
    for (unsigned long i = 0; i < m_events.Events.m_count; ++i) {
        CSoundEvent& event = *m_events.Events.Get(i);
        if (event.IsActive()) {
            if (!event.IsPlaying(this))
                event.Stop(this);
        }
    }
}
