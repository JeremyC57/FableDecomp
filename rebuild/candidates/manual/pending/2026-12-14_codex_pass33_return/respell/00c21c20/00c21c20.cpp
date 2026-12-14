// Leaf: ?Initialise@CSoundEvent@@QAEXPAUCSoundEventManager@@JJJPAUCSample@@PAUCDriver@@JJJPBUSPKPlaybackRequest@@PBUSEventKey@@PBUSVoiceLevels@@_N666@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk event construction via CSoundEventManager::StartEvent.
#define FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
#include "libpk/CSoundEventGroup.h"
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#include "libpk/CSoundEventManager.h"

FABLE_STATIC_ASSERT(offsetof(CSoundEventSet, m_viewD8)==0xd8);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet, m_view198)==0x198);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet, ListeningEvents)==0x1c8);

void CSoundEvent::Initialise(CSoundEventManager* manager, long id, long userData, long priority,
                             CSample* sample, CDriver* driver, long group, long emitterId, long interruptable,
                             const SPKPlaybackRequest* request, const SEventKey* key, const SVoiceLevels* levels,
                             bool trackGain, bool trackPitch, bool trackPosition, bool streamed)
{
    CheckState(0);
    TrackFlags = 0;
    if (trackGain)
        TrackFlags = 1;
    if (trackPitch)
        TrackFlags |= 2;
    if (trackPosition)
        TrackFlags |= 4;
    Index = id;
    Priority = priority;
    // StartEvent exposes the sample as CSample and the reference as CSoundSample.
    Sample.Bind(reinterpret_cast<CSoundSample*>(sample), reinterpret_cast<long>(driver), group, emitterId);
    Pending = interruptable;
    Streamed = streamed;
    Dirty = 0;
    Key = *key;
    PositionHolder.Set(request, levels);
    State = 1;
    manager->m_events.m_viewD8.Add(this);
    manager->m_events.m_view198.Add(this);
    manager->m_events.ListeningEvents.Add(this);
    Active = true;
    UpdateTrackedParameters(manager);
    if (HasPositiveGain(manager))
        Play(manager);
    else
        PlayVirtual(manager);
}
