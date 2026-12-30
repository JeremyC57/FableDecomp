// CSoundEventManager::GetPhysicalPlayer(unsigned long priority) -- hand back a free physical player; when none is free, make the playing event found below the given priority yield its player and hand back the freed one (null when no event can be pre-empted)
// Leaf: ?GetPhysicalPlayer@CSoundEventManager@@QAEPAUCPhysicalPlayer@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C10C90, 60 bytes, thiscall, `ret 4`. Descriptive names (the libpk audio library
//   has no PDB or RTTI); the class set is the landed one: CSoundEventManager (vtable 0x012B2748) with its event set at
//   +0x2C (landed 0x00C10CD0 AssignPendingItems, 0x00C21EB0 FindEntry), CSoundEvent (landed 0x00C216D0).
//   Label correction: the manifest row "CInputProcessRebootGame::ProcessInput" is propagated.
// Caller: the event's physical-play path 0x00C21780 (`push [event+14h] ; call ; test eax,eax ; je` then
//   PlayPhysical 0x00C20A20 with the result as the player).
// Callees: CSoundEventSet::GetFreeSlot 0x00C21E50, CSoundEventSet::FindEntry 0x00C21EB0,
//   CSoundEvent::YieldPhysicalPlayer 0x00C216D0 (state 6 -> 3, frees the player).
// Shape: the early free-slot return and the null-entry return both leave their value in eax (`jne` to the shared exit,
//   and the second `ret 4` returns the null entry).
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
#define FABLE_RETAIL_CSOUNDEVENTSET_PLAYER_POOL
#include "libpk/CSoundEventGroup.h"
#include "libpk/CSoundEventManager.h"

struct CSoundEventEntry {                       // an entry of the set's list of busy players, as 0x00C21EB0 is declared
    unsigned char _pad00[4];
    CSoundEvent*   m_pEvent;                    // +0x04
};

CPhysicalPlayer* CSoundEventManager::GetPhysicalPlayer(unsigned long priority)
{
    void* slot = m_events.GetFreeSlot();
    if (slot)
        return static_cast<CPhysicalPlayer*>(slot);
    CSoundEventEntry* entry = m_events.FindEntry(priority);
    if (!entry)
        return 0;
    entry->m_pEvent->YieldPhysicalPlayer(this);
    return static_cast<CPhysicalPlayer*>(m_events.GetFreeSlot());
}
