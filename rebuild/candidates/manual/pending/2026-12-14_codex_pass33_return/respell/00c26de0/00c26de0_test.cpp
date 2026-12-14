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

static CStreamBuffer* buffer;
static int value;
static long result;
static unsigned calls, releases, destroyed, resumed;
inline long CStreamBuffer::FinishLoading(CSoundEventManager* m,long success) {
    assert(depth==1 && this==buffer && m==owner && success==value && !calls++);
    return result;
}
inline void CSoundEventManager::ResumeWaitingEvents(CSample* s) {
    assert(depth==1 && this==owner && s==expected && s->m_state==(result>=0));
    assert(calls==1 && !releases && !destroyed && !resumed++);
}
inline void CStreamBuffer::Release(CSoundEventManager* m) {
    assert(depth==1 && this==buffer && m==owner && result<0);
    assert(calls==1 && resumed==(expected!=0) && !destroyed && !releases++);
}
inline CStreamBuffer::~CStreamBuffer() {
    assert(this==buffer && !destroyed++);
    if (result<0) assert(depth==1 && releases==1);
    else assert(!depth && !releases);
}
int main()
{
    owner=reinterpret_cast<CSoundEventManager*>(managerImage.bytes);
    { PKCProtectionInstance lock(&g_lock_0143bb14); }
    keep(&CStreamBuffer::FinishLoading);
    keep(&CStreamBuffer::Release);
    keep(&CSoundEventManager::ResumeWaitingEvents);
    CStreamCompletionHandler worker;
    worker.Owner=owner;
    unsigned long sampleImage[sizeof(CSample)/4];
    CSample* sample=reinterpret_cast<CSample*>(sampleImage);
    for (unsigned i=0;i<8192;++i) {
        value=(i&255)-128;
        result=long((i>>9)%3)-1;
        expected=(i&256) ? sample : 0;
        sample->m_state=5;
        buffer=new CStreamBuffer;
        buffer->m_pSample=expected;
        buffer->LoadSuccess=(signed char)value;
        calls=releases=destroyed=resumed=0;
        worker.Process(buffer);
        assert(!depth && enters==leaves && enters==i+2);
        assert(calls==1 && resumed==(expected!=0));
        assert(sample->m_state==(expected ? result>=0 : 5));
        assert(releases==(result<0) && destroyed==releases);
        if (result>=0) { buffer->~CStreamBuffer(); ::operator delete(buffer); }
        assert(destroyed==1);
    }
    puts("00c26de0_TEST PASS");
    return 0;
}
