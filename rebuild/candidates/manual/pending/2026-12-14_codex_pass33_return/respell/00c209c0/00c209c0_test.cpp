#define FABLE_RETAIL_EVENT_RETRY_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#define FABLE_RETAIL_STREAM_SAMPLE_BLOCKS_PASS33
#define FABLE_RETAIL_STREAM_SAMPLE_READ_PASS33
#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#define FABLE_RETAIL_EVENT_ATTACH_SAMPLE_PASS33
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREE_P50
#define FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#define FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
#define FABLE_RETAIL_EVENT_RESUME_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundEventGroup.h"
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#include "libpk/CSoundEventManager.h"
FABLE_STATIC_ASSERT(offsetof(CSoundEventManager,m_events)==0x2c);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,WaitingForData)==0x108);
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include "libpk/CCustomDriver.h"
#include "libpk/CStreamBuffer.h"
FABLE_STATIC_ASSERT(offsetof(CStreamCompletionHandler,Owner)==4);
FABLE_STATIC_ASSERT(offsetof(CStreamBuffer,LoadSuccess)==0x16);
FABLE_STATIC_ASSERT(offsetof(CSample,m_state)==0x1c);
FABLE_STATIC_ASSERT(offsetof(CStreamBuffer,m_state)==0x14);
FABLE_STATIC_ASSERT(offsetof(CStreamBuffer,m_format)==0x18);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,CachedBuffers)==0x258);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,LoadingBuffers)==0x2e8);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,UseStamp)==0x330);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,Pool)==0x334);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,CachedBuffers)==0x258);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,WaitingForPlayer)==0x138);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,WaitingForMemory)==0x168);
#include <assert.h>
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
template<class T> void keep(T p) { if (!p) abort(); }

static CSoundEventManager* manager;
static CSoundEvent* event;
static CStreamBuffer* channel;
static CSample* sample;
static CPhysicalPlayer* physical;
static unsigned trace;
static void mark(unsigned n) { trace=trace*10+n; }
inline void CSoundEvent::CheckState(long state)
{
    assert(this==event && state==3 && State==3);
    mark(1);
}

struct Queue {
    virtual void invalid0() { abort(); }
    virtual void invalid1() { abort(); }
    virtual void invalid2() { abort(); }
    virtual void invalid3() { abort(); }
    virtual void invalid4() { abort(); }
    virtual void invalid5() { abort(); }
    virtual void invalid6() { abort(); }
    virtual void invalid7() { abort(); }

    virtual void remove(CSoundEvent* e) {
        assert(e==event && e->State==3);
        assert(this==reinterpret_cast<Queue*>(&manager->m_events.WaitingForPlayer));
        mark(3);
    }
};
void observePosition() { mark(4); }

struct VirtualSlots {
    virtual void bad0() { abort(); }
    virtual void bad1() { abort(); }
    virtual void getPosition(CSoundEventManager* m,SSamplePlaybackPosition* p) {
        assert(this==reinterpret_cast<VirtualSlots*>(&event->VirtualPlayer));
        assert(m==manager && p==&event->Playback && !event->Channel);
        assert(event->State==3 || event->State==4);
        p->Fraction=.625f;
        p->LoopsRemaining=event->State;
        observePosition();
    }
};

void CStreamBuffer::RemoveUsers(CSoundEventManager* m,long users)
{
    assert(this==channel && this==event->Channel && m==manager && users==long(event->Priority));
    mark(2);
}

int main()
{
    unsigned long actorImage[sizeof(CSoundEvent)/4], systemImage[sizeof(CSoundEventManager)/4];
    unsigned long sampleImage[sizeof(CSample)/4],bufferImage[sizeof(CStreamBuffer)/4];
    CPhysicalPlayer player;
    physical=&player;
    manager=reinterpret_cast<CSoundEventManager*>(systemImage);
    event=reinterpret_cast<CSoundEvent*>(actorImage);
    sample=reinterpret_cast<CSample*>(sampleImage);
    channel=reinterpret_cast<CStreamBuffer*>(bufferImage);
    keep(&CSoundEvent::CheckState);
    new (&manager->m_events.WaitingForPlayer) Queue;

    for (unsigned i=0;i<4096;++i) {
        memset(actorImage,0,sizeof(actorImage));
        event->State=1;
        event->Priority=i;
        event->PositionHolder.m_mode=i&1;
        event->PositionHolder.Value.Position.Z=float(i);
        event->PositionHolder.m_pan=float(i)/1024.f;
        trace=0;

        new (&event->VirtualPlayer) VirtualSlots;
        event->State=3;
        assert(!event->Channel);

        event->Channel=channel;
        assert(event->StopWaitingForPhysicalPlayer(manager)==channel);
        assert(trace==1234);

        assert(!event->Channel && event->State==1);
        assert(event->Playback.Fraction==.625f && event->Playback.LoopsRemaining==3);
    }
    puts("00c209c0_TEST PASS");
    return 0;
}
