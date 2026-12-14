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
#include <assert.h>
#include <new>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

template<class T> void keep(T method) { if (!method) abort(); }
union SampleImage { unsigned long alignment; unsigned char bytes[sizeof(CSample)]; };

union ManagerImage { unsigned long alignment; unsigned char bytes[sizeof(CSoundEventManager)]; };
union BufferImage { unsigned long alignment; unsigned char bytes[sizeof(CStreamBuffer)]; };
static ManagerImage managerImage;
static BufferImage bufferImage;
static CSoundEventManager* owner;
static CStreamBuffer* buffer;
static CSample* sample;
static char calls[64];
static int count;
static long handle;
static void record(char c)
{
    assert(count<63);
    calls[count++]=c;
    calls[count]=0;
}
class Queue {
public:
    char label;
    Queue(char c) : label(c) {}
    virtual void invalid0() { abort(); }
    virtual void invalid1() { abort(); }
    virtual void invalid2() { abort(); }
    virtual void invalid3() { abort(); }
    virtual void invalid4() { abort(); }
    virtual void invalid5() { abort(); }
    virtual void invalid6() { abort(); }
    virtual void invalid7() { abort(); }
    virtual void remove(CStreamBuffer* b) {
        assert(b==buffer);
        record(label);
    }
    virtual void add(CStreamBuffer* b) {
        assert(b==buffer);
        record((char)(label+'a'-'A'));
    }
};
static void prepare() {
    owner=reinterpret_cast<CSoundEventManager*>(managerImage.bytes);
    buffer=reinterpret_cast<CStreamBuffer*>(bufferImage.bytes);
    new (&owner->m_events.CachedBuffers) Queue('C');
    new (&owner->m_events.IdleBuffers) Queue('I');
    new (&owner->m_events.BusyBuffers) Queue('B');
    new (&owner->m_events.LoadingBuffers) Queue('L');
}
static void reset(unsigned i) {
    handle=4+i;
    memset(&bufferImage,i,sizeof(bufferImage));
    buffer->m_handle=handle;
    count=0;
    calls[0]=0;
}

inline void PKCHandleBasedMemoryPool::Free(long h) {
    assert(this==&owner->m_events.Pool && h==handle && buffer->m_handle==h);
    record('F');
}

inline void CSample::Release() {
    assert(this==sample && buffer->m_handle==-1 && !buffer->m_dataSize && buffer->m_pSample==sample);
    --m_references;
    record('R');
}
int main()
{
    prepare();
    keep(&PKCHandleBasedMemoryPool::Free);
    keep(&CSample::Release);
    SampleImage storage;
    sample=reinterpret_cast<CSample*>(storage.bytes);
    for (unsigned i=0;i<8192;++i) {
        reset(i);
        sample->m_references=5;
        buffer->m_pSample=i&256 ? sample : 0;
        unsigned state=i&255;
        buffer->m_state=(unsigned char)state;
        BufferImage expected=bufferImage;
        CStreamBuffer* other=reinterpret_cast<CStreamBuffer*>(expected.bytes);
        if (state==1 || state==3) other->m_state=0;
        other->m_handle=-1;
        other->m_dataSize=0;
        other->m_pSample=0;
        buffer->Release(owner);
        assert(!memcmp(&expected,&bufferImage,sizeof(expected)));
        assert(sample->m_references==(i&256 ? 4 : 5));
        if (i&256) assert(!strcmp(calls,state==1 ? "LFR" : state==3 ? "ICFR" : "FR"));
        else assert(!strcmp(calls,state==1 ? "LF" : state==3 ? "ICF" : "F"));
    }
    puts("00c26390_TEST PASS");
    return 0;
}
