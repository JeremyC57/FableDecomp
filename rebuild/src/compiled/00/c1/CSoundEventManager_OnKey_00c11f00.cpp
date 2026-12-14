// CSoundEventManager::OnKey(unsigned long key) -- unless the manager's event set is busy: update the events, and if it is still not busy, stop the event the set finds below the key (CSoundEventSet::FindItem), then poll the set again
// Naming (sweep1, 2026-10-25): libpk class set CSoundEventManager (vtable 0x012B2748) / CSoundEventSet (its +0x2C
//   member) / CSoundEvent (0xB4 bytes, vtable 0x012B3674): the describer 0x00C21040 called by TraceEvents/
//   TracePlaybacks prints "EventId(", "Priority=", "State='Waiting for data'" / "Playing using physical player";
//   chunk 431/435's CPanel/CPanelItem names came from propagated UI labels (renamed from 00/c1/CPanel_OnKey_00c11f00.cpp).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C11F00, 72 bytes (`ret 4`). Descriptive names (no PDB covers this library):
//   the manifest's "CTCHero_OnInventoryKeyPressed" is propagated. The only caller is 0x00C12A84.
// Callees: CSoundEventSet::TakeFreeEvent @ 0x00C21DF0 (three times; the last result is dropped), CSoundEventManager::UpdateItems
//   @ 0x00C11CB0, CSoundEventSet::FindItem @ 0x00C21E60, CSoundEvent::Stop @ 0x00C21620.
// Shape: the event set address is kept in esi, `this` in edi; both busy exits share the epilogue.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c11f00 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?AcquireEvent@CSoundEventManager@@QAEPAUCSoundEvent@@K@Z
// Flags: /O2 /Oy /W3
// Descriptive: StartEvent uses the result to initialise an event. The key is its priority.
#define FABLE_RETAIL_LIBPK_ACQUIRE_EVENT_PASS33
#define FABLE_RETAIL_CSOUNDEVENTSET_EVENTPOOL
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_C3DVECTOR
#include "libpk/CPKVoiceParams.h"
#include "libpk/CSoundEventManager.h"
FABLE_STATIC_ASSERT(offsetof(CSoundEventManager,m_events)==0x2c);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,Events)==0x30);
FABLE_STATIC_ASSERT(offsetof(CSoundEventManager,m_nextId)==0x88c);

CSoundEvent* CSoundEventManager::AcquireEvent(unsigned long priority)
{
    CSoundEvent* event = m_events.TakeFreeEvent();
    if (!event) {
        UpdateItems();
        event = m_events.TakeFreeEvent();
        if (!event) {
            CSoundEvent* victim = m_events.FindItem(priority);
            if (victim)
                victim->Stop(this);
            event = m_events.TakeFreeEvent();
        }
    }
    return event;
}
