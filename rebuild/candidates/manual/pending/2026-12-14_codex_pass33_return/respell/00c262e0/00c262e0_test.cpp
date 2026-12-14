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

inline void PKCHandleBasedMemoryPool::Lock(long h) {
    assert(this==&owner->m_events.Pool && h==handle);
    record('K');
}

static long prefix,headerSize,compressed;
static unsigned headers;
static void* host[2];
class SampleOps {
public:
    virtual void invalid0() { abort(); }
    virtual void invalid1() { abort(); }
    virtual void invalid2() { abort(); }
    virtual void invalid3() { abort(); }
    virtual long isCompressed() { assert(headers==2); return compressed; }
    virtual long getHeaderSize() { ++headers; return headerSize; }
    virtual long getPosition() { return prefix; }
};
#ifndef FABLE_TEST_BUFFER_LINK
inline void CSoundSample::AddRef() {
    assert(this==reinterpret_cast<CSoundSample*>(sample));
    ++sample->m_references;
}
inline long CSample::GetStreamBlockPrefix() {
    assert(this==sample && m_references==8);
    return prefix;
}
#else
class CStreamBlockReader;
unsigned long __fastcall GetStreamBlockOffset(CStreamBlockReader* reader, unsigned long position) {
    assert(reader==host[1] && position==unsigned(prefix));
    return position;
}

inline void PKCHandleBasedMemoryPool::Free(long h) {
    assert(this==&owner->m_events.Pool && h==handle && buffer->m_handle==h);
    record('F');
}

inline void PKCHandleBasedMemoryPool::Unlock(long h) {
    assert(this==&owner->m_events.Pool && h==handle && buffer->m_users==0);
    record('U');
}

#endif
int main()
{
    prepare();
    keep(&PKCHandleBasedMemoryPool::Lock);
#ifdef FABLE_TEST_BUFFER_LINK
    keep(&PKCHandleBasedMemoryPool::Unlock);
    keep(&PKCHandleBasedMemoryPool::Free);
#else
    keep(&CSoundSample::AddRef);
    keep(&CSample::GetStreamBlockPrefix);
#endif
    SampleImage storage;
    sample=reinterpret_cast<CSample*>(storage.bytes);
    new (storage.bytes) SampleOps;
    sample->m_pHost=reinterpret_cast<CScriptHost*>(host);
    for (unsigned i=0;i<8192;++i) {
        reset(i);
        prefix=(i&1) ? long(i%17) : 0;
        host[1]=(i&1) ? &storage : 0;
        headerSize=i%32;
        compressed=(i>>1)&1;
        headers=0;
        sample->m_references=7;
        sample->m_format.m_length=400+i;
        sample->m_format.m_loopStart=i;
        sample->m_format.m_loopEnd=i+200;
        sample->m_format.m_channels=2;
        sample->m_format.m_codec=1;
        sample->m_format.m_sampleRate=44100;
        BufferImage expected=bufferImage;
        CStreamBuffer* other=reinterpret_cast<CStreamBuffer*>(expected.bytes);
        other->m_state=1;
        other->m_pSample=sample;
        other->m_format=sample->m_format;
        other->m_format.m_length-=headerSize;
        other->m_dataSize=prefix+headerSize;
        other->m_lastUse=0;
        other->m_users=2;
        other->Compressed=(unsigned char)compressed;
        buffer->Attach(owner,sample,handle,2);
        assert(!memcmp(&expected,&bufferImage,sizeof(expected)));
        assert(headers==2 && !strcmp(calls,"lK") && sample->m_references==8);
#ifdef FABLE_TEST_BUFFER_LINK
        if (i&4) {
            buffer->Release(owner);
            assert(!strcmp(calls,"lKLF"));
        } else {
            buffer->m_state=3;
            buffer->m_users=0;
            owner->m_events.UseStamp=i;
            buffer->AddUsers(owner,2);
            buffer->AddUsers(owner,1);
            assert(buffer->m_users==3 && buffer->m_state==2);
            buffer->RemoveUsers(owner,2);
            buffer->RemoveUsers(owner,1);
            assert(!buffer->m_users && buffer->m_state==3 && buffer->m_lastUse==long(i));
            buffer->Release(owner);
            assert(!strcmp(calls,"lKIKbBbBbBUiICF"));
        }
        assert(sample->m_references==7 && !buffer->m_pSample && buffer->m_handle==-1);
#endif
    }
    puts("00c262e0_TEST PASS");
    return 0;
}
