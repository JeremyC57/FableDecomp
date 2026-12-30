// CSoundEvent::SetPriority(CSoundEventManager* manager, long priority) -- move the event to a new priority: take it out of its state's queue (waiting for a physical player: the channel and the manager's queue; waiting for memory: that queue; playing physically: the channel at twice the priority) and out of the manager's priority list, store the priority, then put it back everywhere
// Leaf: ?SetPriority@CSoundEvent@@QAEXPAUCSoundEventManager@@J@Z
// Descriptive: libpk has no PDB record; the name and its basis are in rebuild/oracles/descriptive_names.tsv.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C20CE0, 261 bytes (thiscall, `ret 8`). The bound spelling
//   ?SetPriority@CSoundEvent@@QAEXPAUCSoundEventManager@@J@Z (reloc_bindings, landed caller EventStop 0x00C20DF0, which calls
//   it with priority 1); only caller 0x00C20E02. Descriptive names (no PDB or RTTI covers libpk); the manifest's
//   "EquipmentState_UpdateInventory" is propagated.
// Callees: CheckState 0x00C20720 (-1), CStreamBuffer::RemoveUsers 0x00C26480 /
//   CStreamBuffer::AddUsers 0x00C26410 (thiscall: manager, priority), the manager's event lists' Remove / Add (slots 8 / 9)
//   on +0x164 (state 3), +0x194 (state 4) and +0x1C4 (the priority list).
// Layout: the landed CSoundEvent / CSoundEventManager model of EventStop 0x00C20DF0, plus the manager's list at +0x1C4.
// Shape: the state is re-read after the list updates; the priority test returns through the final epilogue.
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
#include "libpk/CAudioFormat.h"
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#include "libpk/CStreamBuffer.h"

void CSoundEvent::SetPriority(CSoundEventManager* manager, long priority)
{
    CheckState(-1);
    if (priority == Priority)
        return;
    if (State == 3) {
        Channel->RemoveUsers(manager, Priority);
        manager->m_events.WaitingForPlayer.Remove(this);
    } else if (State == 4)
        manager->m_events.WaitingForMemory.Remove(this);
    else if (State == 6)
        Channel->RemoveUsers(manager, Priority * 2);
    manager->m_events.m_view198.Remove(this);           // the list of all events in the order of their priority
    Priority = priority;
    manager->m_events.m_view198.Add(this);
    if (State == 3) {
        Channel->AddUsers(manager, Priority);
        manager->m_events.WaitingForPlayer.Add(this);
    } else if (State == 4)
        manager->m_events.WaitingForMemory.Add(this);
    else if (State == 6)
        Channel->AddUsers(manager, Priority * 2);
}
