"""d2.py: the event rows on shared classes"""
BLK='''#define FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG
#define FABLE_RETAIL_STATE_OWNER_PASS33
#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_RETRY_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#define FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
#define FABLE_RETAIL_EVENT_RESUME_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
'''
SM='''#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
'''
EN='#define FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_POSITION_PASS23\n#define FABLE_RETAIL_CSOUNDEVENTMANAGER_ENGINE_SLOT_NAMES\n'
LOCK='extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14\n\n'
ACT='#define FABLE_RETAIL_CSOUNDEVENT_EVENT_PASSES\n'; PASS='#define FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_PASSES\n'; POOL='#define FABLE_RETAIL_CSOUNDEVENTSET_EVENTPOOL\n'
INC='#include "libpk/CSoundEventGroup.h"\n#include "libpk/CSoundEventManager.h"\n'; PI='#include "libpk/PKCProtectionInstance.h"\n'
B={}
W=BLK+SM+INC
B['00c20880']=W+'''
void CSoundEvent::WaitForMemory(CSoundEventManager* manager)
{
    CheckState(1);
    manager->m_events.WaitingForMemory.Add(this);
    CSample* sample = Sample.GetSample();
    VirtualPlayer.Start(sample, &Playback, PositionHolder.GetPitch(manager));
    State = 4;
}
'''
B['00c20950']=W+'''#include "libpk/CAudioFormat.h"
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#include "libpk/CStreamBuffer.h"

void CSoundEvent::WaitForPhysicalPlayer(CSoundEventManager* manager, CStreamBuffer* channel)
{
    CheckState(1);
    Channel = channel;
    CSample* sample = Sample.GetSample();
    VirtualPlayer.Start(sample, &Playback, PositionHolder.GetPitch(manager));
    manager->m_events.WaitingForPlayer.Add(this);
    Channel->AddUsers(manager, Priority);
    State = 3;
}
'''
B['00c20b00']=W+'''
void CSoundEvent::PlayVirtual(CSoundEventManager* manager)
{
    CheckState(1);
    CSample* sample = Sample.GetSample();
    VirtualPlayer.Start(sample, &Playback, PositionHolder.GetPitch(manager));
    State = 5;
}
'''
B['00c12270']=BLK+POOL+SM+PASS+PI+INC+LOCK+'''void CSoundEventManager::DetachBuffer(CStreamBuffer* buffer)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    for (unsigned long i = 0; i < m_events.Events.m_count; ++i) {
        CSoundEvent* event = m_events.Events.Get(i);
        if (event->Channel == buffer)
            event->Restart(this);
    }
}
'''
B['00c11cb0']=BLK+POOL+ACT+SM+PASS+INC+'''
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
'''
B['00c12720']='''#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"
'''+BLK+POOL+ACT+SM+PASS+EN+'#include "engine/LHA_CEventPlayOptions.h"\n'+PI+INC+LOCK+'''inline void TraceOutput(const CString&) { }   // the release build's trace sink: compiled out, its argument still built

void CSoundEventManager::TraceEvents()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    UpdateItems();
    for (unsigned long i = 0; i < GetNumEvents(); ++i) {
        CSoundEvent* event = GetEvent(i);
        if (event->IsActive())
            TraceOutput(event->Describe(this));
    }
}
'''
B['00c12880']='''#define FABLE_RETAIL_POSITIONAL_AUDIO_RESOURCES
'''+BLK+POOL+ACT+SM+PASS+EN+'#include "engine/LHA_CEventPlayOptions.h"\n'+PI+INC+'''#include "libpk/CAudioResources.h"
'''+LOCK+'''void CSoundEventManager::Update()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    for (unsigned long i = 0; i < GetNumEvents(); ++i) {
        CSoundEvent* event = GetEvent(i);
        if (event->IsActive())
            event->Update(this, Member7c8);
    }
    Member7c8 = 0;
    AssignPendingItems();
    UpdateReverb();
    Resources->Update();
}
'''
import re
for r,b in B.items():
    t=open('src0/%s.cpp'%r).read(); f=re.findall(r'^// Leaf: *(\S+)',t,re.M)[-1]; open('v/%s.cpp'%r,'w').write('// Leaf: %s\n'%f+b)
print(*B)
