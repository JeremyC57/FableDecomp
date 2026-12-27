#define FABLE_RETAIL_MEMORY_SAMPLE_PASS33
#define FABLE_RETAIL_STREAM_SAMPLE_READ_PASS33
#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#define FABLE_RETAIL_BANK_CLASS
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_SCRIPT_HOST_PLAY_STRUCT_PASS33
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include "libpk/CStreamSoundBank.h"
FABLE_STATIC_ASSERT(sizeof(CSample)==0x20);
FABLE_STATIC_ASSERT(sizeof(CMemorySample)==0x28);
FABLE_STATIC_ASSERT(offsetof(CStreamSoundBank,m_samples)==0x2c);
FABLE_STATIC_ASSERT(offsetof(CMemorySample,Data)==0x20);

#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
typedef CPtrArray<CSample*> m_samples;
union HostSpace { unsigned long words[sizeof(CStreamSoundBank)/4]; };
union SampleSpace { unsigned long words[sizeof(CMemorySample)/4]; };

static unsigned stage,baseDone,derivedDone,grows,removes;
static CStreamSoundBank* expected;
static CAudioFormat format;
static void* block;
static unsigned int encoding;
static unsigned failNext;

void* __cdecl operator new(size_t n) {
    assert(n==sizeof(CMemorySample));
    if (failNext) { failNext=0; return 0; }
    return malloc(n);
}
void __cdecl operator delete(void* p) throw() { free(p); }

CSample::CSample(CStreamSoundBank* host,const CAudioFormat& source)
    : m_pHost(host),m_format(source),m_state(1),m_references(0) {
    assert(!stage && expected==host && !memcmp(&source,&format,sizeof(source)));
    ++stage;
}

CMemorySample::CMemorySample(CStreamSoundBank* host,void* data,unsigned int riff,const CAudioFormat& source)
    : CSample(host,source),Data(data),ContainsRiffEncoding(riff) {
    assert(expected==host && data==block && riff==encoding);
}
CMemorySample::~CMemorySample() { ++derivedDone; }
CSample::~CSample() { assert(m_pHost==expected); ++baseDone; }

long CSample::ReadIntoBuffer(CSoundEventManager*,CStreamBuffer*) { abort(); return 0; }
long CSample::GetHeaderSize() { abort(); return 0; }
long CSample::GetStreamPosition() { abort(); return 0; }
long CMemorySample::CopyData(void*) { abort(); return 0; }
long CMemorySample::IsStreamed() { abort(); return 0; }
long CMemorySample::IsCompressed() { abort(); return 0; }

int main() {
    for (unsigned i=0;i<8192;++i) {

        HostSpace space;
        expected=reinterpret_cast<CStreamSoundBank*>(&space);
        CSample* entries[2]={0,0};
        expected->m_samples.m_capacity=i&1;
        expected->m_samples.m_count=0;
        expected->m_samples.m_data=entries;
        memset(&format,i,sizeof(format));
        format.m_sampleRate=8000+i;
        block=i&2 ? entries : 0;
        encoding=i*67;
        stage=baseDone=derivedDone=grows=removes=0;

        failNext=i&4;
        CSample* result=expected->CreateMemorySample(format,block,encoding);
        if(i&4) { assert(!result && !stage && !failNext); continue; }
        CMemorySample* sample=static_cast<CMemorySample*>(result);

        assert(sample && sample->m_pHost==expected && sample->Data==block);
        assert(sample->ContainsRiffEncoding==encoding && sample->m_state==1 && !sample->m_references);
        assert(!memcmp(&sample->m_format,&format,sizeof(format)));
        delete sample;
        assert(baseDone==1);
        assert(derivedDone==1);

    }
    puts("00c0e770_TEST PASS");
    return 0;
}
