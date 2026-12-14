#define FABLE_RETAIL_MEMORY_SAMPLE_PASS33
#define FABLE_RETAIL_STREAM_SAMPLE_READ_PASS33
#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_SCRIPT_HOST_PLAY_STRUCT_PASS33
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include "libpk/CScriptHost.h"
FABLE_STATIC_ASSERT(sizeof(CSample)==0x20);
FABLE_STATIC_ASSERT(sizeof(CMemorySample)==0x28);
FABLE_STATIC_ASSERT(offsetof(CScriptHost,Samples)==0x2c);
FABLE_STATIC_ASSERT(offsetof(CMemorySample,Data)==0x20);

#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
typedef CPtrArray<CSample*> Samples;
union HostSpace { unsigned long words[sizeof(CScriptHost)/4]; };
union SampleSpace { unsigned long words[sizeof(CMemorySample)/4]; };

void* __cdecl operator new[](unsigned int);
void __cdecl operator delete[](void*);

int main() {
    for (unsigned i=0;i<8192;++i) {

        unsigned n=i%17,extra=1+i%19;
        Samples a={n?new CSample*[n]:0,n,n};
        SampleSpace values[17];
        for (unsigned j=0;j<n;++j) a.m_data[j]=reinterpret_cast<CSample*>(values+j);
        a.Grow(extra);
        assert(a.m_data && a.m_capacity==n+extra && a.m_count==n);
        for (unsigned k=0;k<n;++k) assert(a.m_data[k]==reinterpret_cast<CSample*>(values+k));
        delete[] a.m_data;

    }
    puts("00c1eb30_TEST PASS");
    return 0;
}
