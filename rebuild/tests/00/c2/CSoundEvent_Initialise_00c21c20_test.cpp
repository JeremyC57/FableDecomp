#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <new>
#define FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
#include "libpk/CSoundEventGroup.h"
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_EVENT_PARAMS_CALLBACK_PASS32
#include "libpk/CSoundEventManager.h"

static CSoundEvent* subject;
static CSoundEventManager* manager;
static int step, sampleNumber;
static void require(bool condition) { if (!condition) abort(); }
struct ListProbe {
    int ordinal;
    explicit ListProbe(int index) : ordinal(index) {}
    virtual void Slot0() { abort(); }
    virtual void Slot1() { abort(); }
    virtual void Slot2() { abort(); }
    virtual void Slot3() { abort(); }
    virtual void Slot4() { abort(); }
    virtual void Slot5() { abort(); }
    virtual void Slot6() { abort(); }
    virtual void Slot7() { abort(); }
    virtual void Slot8() { abort(); }
    virtual void Add(CSoundEvent* item) {
        require(item == subject && item->State == 1 && item->Dirty == 0);
        require(!item->Active && ++step == ordinal);
        require(item->PositionHolder.m_userPitch == sampleNumber+0.5f);
    }
};
#ifndef FABLE_TEST_INIT_OWNERS
inline void CSoundEvent::CheckState(long expected) { require(expected==0 && State==0); }
inline void CSampleRef::Bind(CSoundSample* p, long a, long b, long c) {
    Sample=p;
    ++reinterpret_cast<unsigned short*>(p)[15];
    Key1=a; Key2=b; Key3=c;
}
inline void CQuadHolder::Set(const SPKPlaybackRequest* request, const SVoiceLevels* levels) {
    m_mode=request->Is3D;
    m_userPitch=levels->VoicePitch;
}
#endif
#ifndef FABLE_TEST_INIT_UPDATE
inline void CSoundEvent::UpdateTrackedParameters(CSoundEventManager* owner) {
    require(this==subject && owner==manager && Active && step==3);
    ++step;
}
#else
inline CSoundPosition CQuadHolder::GetValue() const { abort(); return Value; }
inline void CSoundEvent::SetUserGain(float) { abort(); }
inline void CSoundEvent::SetUserPitch(float) { abort(); }
inline void CSoundEvent::Set2DPosition(float) { abort(); }
inline void CSoundEvent::Set3DPosition(const CSoundPosition&) { abort(); }
#endif
inline long CSoundEvent::HasPositiveGain(CSoundEventManager* owner) {
    require(this==subject && owner==manager && Active);
#ifdef FABLE_TEST_INIT_UPDATE
    require(step==3);
#else
    require(step==4);
#endif
    step=5;
    return (sampleNumber&32) ? -1 : 0;
}
inline void CSoundEvent::Play(CSoundEventManager* owner) {
    require(this==subject && manager==owner && step==5);
    step=6;
}
inline void CSoundEvent::PlayVirtual(CSoundEventManager* owner) {
    require(this==subject && manager==owner && step==5);
    step=7;
}
template<class T> static void retain(T function) { require(function!=0); }
int main() {
#ifndef FABLE_TEST_INIT_OWNERS
    retain(&CSoundEvent::CheckState);
    retain(&CSampleRef::Bind);
    retain(&CQuadHolder::Set);
#endif
#ifndef FABLE_TEST_INIT_UPDATE
    retain(&CSoundEvent::UpdateTrackedParameters);
#else
    retain(&CQuadHolder::GetValue);
    retain(&CSoundEvent::SetUserPitch);
    retain(&CSoundEvent::Set2DPosition);
    retain(static_cast<void (CSoundEvent::*)(float)>(&CSoundEvent::SetUserGain));
    retain(static_cast<void (CSoundEvent::*)(const CSoundPosition&)>(&CSoundEvent::Set3DPosition));
#endif
    retain(&CSoundEvent::HasPositiveGain);
    retain(&CSoundEvent::Play);
    retain(&CSoundEvent::PlayVirtual);
    union { unsigned long align; unsigned char bytes[sizeof(CSoundEventManager)]; } host;
    union { unsigned long align; unsigned char bytes[sizeof(CSoundEvent)]; } data;
    union { unsigned long align; unsigned char bytes[sizeof(SPKPlaybackRequest)]; } setup;
    memset(host.bytes,0,sizeof(host));
    manager=reinterpret_cast<CSoundEventManager*>(host.bytes);
    subject=reinterpret_cast<CSoundEvent*>(data.bytes);
    SPKPlaybackRequest* request=reinterpret_cast<SPKPlaybackRequest*>(setup.bytes);
    new (host.bytes+0x104) ListProbe(1);
    new (host.bytes+0x1c4) ListProbe(2);
    new (host.bytes+0x1f4) ListProbe(3);
    int driverTag;
    CDriver* driver=reinterpret_cast<CDriver*>(&driverTag);
    unsigned short refs[16]={0};
    CSample* sample=reinterpret_cast<CSample*>(refs);
    SVoiceLevels levels;
    for(int i=0;i<16384;++i) {
        sampleNumber=i;
        step=0;
        memset(data.bytes,0xcd,sizeof(data));
        memset(setup.bytes,0,sizeof(setup));
        request->Is3D=(i>>4)&1;
        subject->State=0;
        subject->Active=false;
        levels.VoicePitch=i+0.5f;
        SEventKey key={i*33,-i};
        subject->Initialise(manager,-i,i+1,i*13,sample,driver,i-3,2*i,i&1,request,&key,&levels,
                            (i&1)!=0,(i&2)!=0,(i&4)!=0,(i&8)!=0);
        require(step==((i&32)?6:7));
        require(refs[15]==i+1 && subject->Sample.Sample==reinterpret_cast<CSoundSample*>(sample));
        require(subject->Sample.Key1==reinterpret_cast<long>(driver));
        require(subject->Sample.Key2==i-3 && subject->Sample.Key3==2*i);
        require(subject->Index==-i && subject->Priority==13u*i && subject->Pending==unsigned(i&1));
        require(subject->TrackFlags==(i&7) && subject->Streamed==((i&8)!=0));
        require(subject->PositionHolder.m_mode==long(request->Is3D));
        require(subject->Key.m_flags==i*33 && subject->Key.m_delay==-i);
        require(subject->Active && subject->State==1 && subject->Dirty==0);
        require(data.bytes[0x10]==0xcd && data.bytes[0x2d]==0xcd && data.bytes[0xb1]==0xcd);
    }
    puts("00c21c20_TEST PASS (16384 event initialisations)");
    return 0;
}
