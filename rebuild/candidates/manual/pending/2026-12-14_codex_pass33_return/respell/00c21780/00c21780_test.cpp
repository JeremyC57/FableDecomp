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

#include "libpk/CAudioParamBlock.h"
static CSoundEventManager* manager;
static CSoundEvent* event;
static CSample* sample;
static CStreamBuffer *cached,*fresh;
static CPhysicalPlayer* available;
static int which, starts, loads, attaches, finishes, stops, disposed, attempts, lookups;
static int expectedState;
class SampleSlots {
public:
    virtual void invalid() { abort(); }
    virtual long read(CSoundEventManager* m,CStreamBuffer* b) {
        assert(m==manager && b==fresh);
        ++starts;
        return which==6 ? -1 : 0;
    }
    virtual void invalid2() { abort(); }
    virtual long streamed() { return which==5 || which==6; }
};

struct Queue {
    virtual void invalid0() { abort(); }
    virtual void invalid1() { abort(); }
    virtual void invalid2() { abort(); }
    virtual void invalid3() { abort(); }
    virtual void invalid4() { abort(); }
    virtual void invalid5() { abort(); }
    virtual void invalid6() { abort(); }
    virtual void invalid7() { abort(); }
    virtual void invalid8() { abort(); }
    virtual void add(CSoundEvent* e) { assert(e==event && event->State==1); }
    virtual void invalid10() { abort(); }
    virtual void invalid11() { abort(); }
    virtual void invalid12() { abort(); }
    virtual void invalid13() { abort(); }
    virtual void invalid14() { abort(); }
    virtual void invalid15() { abort(); }
    virtual void invalid16() { abort(); }

    virtual CStreamBuffer* lookup(CSample** key) {
        assert(*key==sample);
        ++lookups;
        return cached;
    }
};
inline void CSoundEvent::Stop(CSoundEventManager* m) {
    assert(this==event && manager==m && State==1);
    ++stops;
    State=0;
}
inline long CSoundEventSet::AllocateHandle(CSoundEventManager* m,long bytes,long users) {
    assert(m==manager && this==&manager->m_events && bytes==128 && users==long(event->Priority));
    ++attempts;
    return which==3 ? -1 : 17;
}
inline CPhysicalPlayer* CSoundEventManager::GetPhysicalPlayer(unsigned long priority) {
    assert(this==manager && priority==event->Priority);
    return available;
}
inline long CSample::LoadData(CSoundEventManager* m,CStreamBuffer* b) {
    assert(this==sample && m==manager && b==fresh);
    ++loads;
    return which==7 ? -1 : 0;
}
inline void CStreamBuffer::Attach(CSoundEventManager* m,CSample* s,long h,long users) {
    assert(m==manager && s==sample && h==17 && users==long(event->Priority) && !fresh);
    assert(m_handle==-1 && !m_pSample && !m_state);
    ++attaches;
    fresh=this;
}
inline long CStreamBuffer::FinishLoading(CSoundEventManager* m,long ok) {
    assert(this==fresh && m==manager && ok==(which!=6 && which!=7));
    ++finishes;
    return (which==8 || !ok) ? -1 : 0;
}
inline void CStreamBuffer::Release(CSoundEventManager* m) {
    assert(this==fresh && m==manager && finishes==1);
    ++disposed;
}
inline CStreamBuffer::~CStreamBuffer() { if (this==fresh) fresh=0; }
#ifndef FABLE_TEST_EVENT_PLAY_LINK
inline CStreamBuffer::CStreamBuffer() : m_handle(-1),m_pSample(0),m_state(0) {}
inline void CSoundEvent::CheckState(long x) { assert(this==event && State==x && x==1); }
inline CSample* CSampleRef::GetSample() { assert(this==&event->Sample); return sample; }
inline long CSample::GetPaddedSize() { assert(this==sample); return 128; }
inline void CSoundEvent::WaitForData(CSoundEventManager* m) { assert(this==event && m==manager); State=2; }
inline void CSoundEvent::WaitForMemory(CSoundEventManager* m) { assert(this==event && m==manager); State=4; }
inline void CSoundEvent::WaitForPhysicalPlayer(CSoundEventManager* m,CStreamBuffer* b) {
    assert(this==event && m==manager && b==(cached ? cached : fresh) && !available);
    State=3;
}
inline void CSoundEvent::PlayPhysical(CSoundEventManager* m,CStreamBuffer* b,CPhysicalPlayer* player) {
    assert(this==event && m==manager && b==(cached ? cached : fresh) && player==available && player);
    State=6;
}
#else
static CAudioParamBlock* parameters;
inline long CSample::GetStreamBlockPrefix() { assert(this==sample); return 6; }
inline long CSample::GetStreamBlockPadding() { assert(this==sample); return 2; }
inline float CAudioParamBlock::GetPitch(float v,unsigned short mask) const {
    assert(this==parameters && mask==0 && v==.75f);
    return v;
}
inline void CVirtualPlayer::Start(CSample* s,SSamplePlaybackPosition* at,float value) {
    assert(s==sample && this==&event->VirtualPlayer && at==&event->Playback && value==.75f);
}
inline void CStreamBuffer::AddUsers(CSoundEventManager* m,long users) {
    assert(this==(cached ? cached : fresh) && m==manager && users==long(event->Priority)*(available ? 2 : 1));
}
inline float CQuadHolder::GetGain(const CSoundEventManager* m) const {
    assert(m==manager && this==&event->PositionHolder);
    return .5f;
}
inline void CPhysicalPlayer::Play(CSoundEventManager* m,SPlayDesc* desc,CSoundEvent* e,SSamplePlaybackPosition* at,float pitch,float gain) {
    assert(this==available && m==manager && e==event && at==&event->Playback);
    assert(pitch==.75f && gain==.5f && desc->Mode==e->PositionHolder.m_mode);
    if (desc->Mode) assert(desc->Position.Position.Z==2.75f);
    else assert(desc->Pan==-.25f);
}
#endif
int main()
{
    unsigned long managerImage[sizeof(CSoundEventManager)/4]={0};
    unsigned long eventImage[sizeof(CSoundEvent)/4]={0};
    unsigned long sampleImage[sizeof(CSample)/4]={0};
    manager=reinterpret_cast<CSoundEventManager*>(managerImage);
    event=reinterpret_cast<CSoundEvent*>(eventImage);
    sample=reinterpret_cast<CSample*>(sampleImage);
    new(sample) SampleSlots;
    new(&manager->m_events.CachedBuffers) Queue;
    new(&manager->m_events.WaitingForData) Queue;
    new(&manager->m_events.WaitingForMemory) Queue;
    new(&manager->m_events.WaitingForPlayer) Queue;
    keep(&CSoundEvent::Stop);
    keep(&CSoundEventSet::AllocateHandle);
    keep(&CSoundEventManager::GetPhysicalPlayer);
    keep(&CSample::LoadData);
    keep(&CStreamBuffer::Attach);
    keep(&CStreamBuffer::FinishLoading);
    keep(&CStreamBuffer::Release);
#ifndef FABLE_TEST_EVENT_PLAY_LINK
    keep(&CSoundEvent::CheckState);
    keep(&CSampleRef::GetSample);
    keep(&CSample::GetPaddedSize);
    keep(&CSoundEvent::WaitForData);
    keep(&CSoundEvent::WaitForMemory);
    keep(&CSoundEvent::WaitForPhysicalPlayer);
    keep(&CSoundEvent::PlayPhysical);
#else
    keep(&CSample::GetStreamBlockPrefix);
    keep(&CSample::GetStreamBlockPadding);
    keep(&CAudioParamBlock::GetPitch);
    keep(&CVirtualPlayer::Start);
    keep(&CStreamBuffer::AddUsers);
    keep(&CQuadHolder::GetGain);
    keep(&CPhysicalPlayer::Play);
    unsigned long params[sizeof(CAudioParamBlock)/4];
    parameters=reinterpret_cast<CAudioParamBlock*>(params);
    void* system[16]={0};
    system[13]=parameters;
    reinterpret_cast<void**>(managerImage)[1]=system;
#endif
    CStreamBuffer existing;
    CPhysicalPlayer player;
    for (unsigned i=0;i<9216;++i) {
        which=i%9;
        unsigned mask=i/9;
        starts=loads=attaches=finishes=stops=disposed=attempts=lookups=0;
        sample->m_state=which==0 ? 0 : which==2 ? 2 : 1;
        sample->m_format.m_length=120;
        cached=which==1 ? &existing : 0;
        available=(mask&1) ? &player : 0;
        event->Priority=1+mask;
        event->State=1;
        event->Sample.Sample=reinterpret_cast<CSoundSample*>(sample);
        event->PositionHolder.m_mode=(mask&2)!=0;
        event->PositionHolder.Value.Position.Z=2.75f;
        event->PositionHolder.m_pan=-.25f;
        event->PositionHolder.m_basePitch=1.f;
        event->PositionHolder.m_userPitch=.75f;
        event->Play(manager);
        expectedState=which==0 || which>=6 ? 0 : which==2 || which==5 ? 2 : which==3 ? 4 : available ? 6 : 3;
        assert(event->State==expectedState && stops==(!expectedState));
        assert(lookups==(which!=0 && which!=2) && attempts==(which>=3));
        assert(attaches==(which>=4) && starts==(which==5 || which==6));
        assert(loads==(which==4 || which>=7) && finishes==(which==4 || which>=6));
        assert(disposed==(which>=6));
        assert((fresh!=0)==(which==4 || which==5));
        if (which>=7) assert(!sample->m_state);
        if (expectedState==2) assert(sample->m_state==2);
        if (fresh) delete fresh;
        assert(!fresh);
    }
    puts("00c21780_TEST PASS");
    return 0;
}
