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

int main() {
    for (unsigned i=0;i<8192;++i) {

        SampleSpace image;
        memset(&image,i,sizeof(image));
        CMemorySample& v=*reinterpret_cast<CMemorySample*>(&image);

        unsigned char source[67],dest[69]; memset(dest,0,sizeof(dest));
        memset(source,1+i%255,sizeof(source));
        v.Data=i&1 ? source : 0;
        unsigned count=i%68;
        v.m_format.m_length=count;
        assert(v.CMemorySample::CopyData(dest+1)==(v.Data?0:-1));
        if(v.Data) assert(!memcmp(dest+1,source,count));
        assert(!dest[0] && !dest[count+1]);

    }
    puts("00c1e090_TEST PASS");
    return 0;
}
