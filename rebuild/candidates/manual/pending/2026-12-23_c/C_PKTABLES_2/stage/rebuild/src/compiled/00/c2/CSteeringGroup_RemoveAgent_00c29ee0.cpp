// CSoundEventGroup::RemoveEvent(CSoundEventManager* manager, CSoundEvent* event) -- unlink an event from the group's singly linked list; when the last one has left, take the group off the active groups, clear its index and give it back to the pool
// Leaf: ?RemoveEvent@CSoundEventGroup@@QAEXPAUCSoundEventManager@@PAUCSoundEvent@@@Z
// Naming (kit C_PKTABLES_2, 2026-12-25): the event is `struct CSoundEvent` in the name, as in the landed list functions PKCTRList<CSoundEvent> (was `class`).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C29EE0, length 112 bytes (101 + int3 padding), `ret 8`.
// Caller: CSoundEvent::Stop 0x00C21620 (call 0x00C2165B: `if (Group) Group->RemoveEvent(manager, this)`), whose landed text uses this name.
// Callees: Remove, slot 8 of the list of active groups at set +0xD8 (manager +0x104), and CSoundEventSet::ReturnGroup 0x00C222B0 on the manager's set (+0x2C).
// Name: descriptive (libpk has no PDB and no RTTI). It was landed as CSteeringGroup::RemoveAgent.
// Shape: the head test first (`cmp eax,ecx ; jne`), the predecessor walk as a rotated top-tested while, the two clears from one zero register, then the empty test; the index reset sits between the push and
//   the call of ReturnGroup (source order: list, index, ReturnGroup).
#define FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG
#define FABLE_RETAIL_EVENT_LIST_PLAY_PASS33
#define FABLE_RETAIL_STATE_OWNER_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_FREE
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundEventGroup.h"
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
struct CSoundSystem;
#include "libpk/CSoundEventManager.h"

void CSoundEventGroup::RemoveEvent(CSoundEventManager* manager, CSoundEvent* event)
{
    if (First == event) {
        First = event->Next;
    } else {
        CSoundEvent* prev = First;
        while (prev->Next != event)
            prev = prev->Next;
        prev->Next = event->Next;
    }
    event->Next = 0;
    event->Group = 0;
    if (First == 0) {
        manager->m_events.ActiveGroups.Remove(this);
        Index = -1;
        manager->m_events.ReturnGroup(this);
    }
}
