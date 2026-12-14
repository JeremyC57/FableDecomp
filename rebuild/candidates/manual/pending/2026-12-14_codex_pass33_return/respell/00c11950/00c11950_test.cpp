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
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#include <assert.h>

union EventImage { unsigned long align; unsigned char bytes[sizeof(CSoundEvent)]; };
union ManagerImage { unsigned long align; unsigned char bytes[sizeof(CSoundEventManager)]; };
static ManagerImage managerImage;
static CSoundEventManager* owner;
static CSample* expected;
static EventImage objects[16];
static CSoundEvent* item(unsigned i) { assert(i<16); return reinterpret_cast<CSoundEvent*>(objects[i].bytes); }
static unsigned complete, total, finds, depth, enters, leaves;
template<class T> void keep(T p) { if (!p) abort(); }

inline PKCCriticalSection::PKCCriticalSection() {}
inline PKCCriticalSection::~PKCCriticalSection() {}
PKCCriticalSection g_lock_0143bb14;
inline PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* s) : m_pSection(s),m_tick(++enters)
{
    assert(!depth && s==&g_lock_0143bb14);
    ++depth;
}
inline PKCProtectionInstance::~PKCProtectionInstance()
{
    assert(depth==1 && m_pSection==&g_lock_0143bb14 && enters==m_tick);
    --depth;
    ++leaves;
}

#ifndef FABLE_TEST_EVENT_RESUME_LINK
inline CSoundEvent* CSoundEventSet::FindWaitingForData(CSample* key)
{
    assert(this==&owner->m_events && key==expected && depth==1);
    assert(finds++==complete);
    return complete==total ? 0 : item(complete);
}
inline void CSoundEvent::ResumeAfterData(CSoundEventManager* m)
{
    assert(this==item(complete) && State==2 && m==owner && depth==1 && finds==complete+1);
    State=3;
    ++complete;
}
#else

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
    virtual void invalid9() { abort(); }
    virtual void invalid10() { abort(); }
    virtual void invalid11() { abort(); }
    virtual void invalid12() { abort(); }
    virtual void invalid13() { abort(); }
    virtual void invalid14() { abort(); }
    virtual void invalid15() { abort(); }
    virtual void invalid16() { abort(); }
    virtual CSoundEvent* find(CSample** key) {
        assert(this==reinterpret_cast<Queue*>(&owner->m_events.WaitingForData));
        assert(key && *key==expected);
        *key=0;
        assert(complete==finds);
        ++finds;
        return complete==total ? 0 : item(complete);
    }
};

inline void CSoundEvent::StopWaitingForData(CSoundEventManager* m)
{
    assert(this==item(complete) && State==2 && m==owner && depth==1 && finds==complete+1);
    State=1;
}
inline void CSoundEvent::Play(CSoundEventManager* m)
{
    assert(this==item(complete) && State==1 && m==owner && depth==1);
    State=3;
    ++complete;
}
#endif
int main()
{
    owner=reinterpret_cast<CSoundEventManager*>(managerImage.bytes);
    { PKCProtectionInstance lock(&g_lock_0143bb14); }
#ifdef FABLE_TEST_EVENT_RESUME_LINK
    new (&owner->m_events.WaitingForData) Queue;
    keep(&CSoundEvent::StopWaitingForData);
    keep(&CSoundEvent::Play);
#else
    keep(&CSoundEventSet::FindWaitingForData);
    keep(&CSoundEvent::ResumeAfterData);
#endif
    ManagerImage before=managerImage;
    for (unsigned i=0;i<8192;++i) {
        expected=(i&32) ? reinterpret_cast<CSample*>(&before) : 0;
        total=i%17;
        finds=complete=0;
        for (unsigned k=0;k<16;++k) item(k)->State=2;
        owner->ResumeWaitingEvents(expected);
        assert(!depth && enters==leaves && enters==i+2);
        assert(complete==total && finds==total+1);
        for (unsigned j=0;j<16;++j) assert(item(j)->State==(j<total ? 3 : 2));
        assert(!memcmp(&before,&managerImage,sizeof(before)));
    }
    puts("00c11950_TEST PASS");
    return 0;
}
