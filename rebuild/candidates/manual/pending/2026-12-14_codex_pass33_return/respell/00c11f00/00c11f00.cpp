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
