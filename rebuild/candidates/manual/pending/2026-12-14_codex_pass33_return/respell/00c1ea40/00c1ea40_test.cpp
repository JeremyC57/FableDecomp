#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include <stddef.h>
#include "libpk/CCustomDriver.h"
FABLE_STATIC_ASSERT(offsetof(CSample,m_references)==0x1e);
#include <assert.h>
#include <new>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

template<class T> void keep(T method) { if (!method) abort(); }
union SampleImage { unsigned long alignment; unsigned char bytes[sizeof(CSample)]; };

int main()
{
    SampleImage image;
    CSample* sample=reinterpret_cast<CSample*>(image.bytes);
    for (unsigned i=0;i<65536;++i) {
        memset(&image,i,sizeof(image));
        sample->m_references=(unsigned short)i;
        SampleImage expected=image;
        reinterpret_cast<CSample*>(expected.bytes)->m_references=(unsigned short)(i-1);
        sample->Release();
        assert(!memcmp(&image,&expected,sizeof(image)));
    }
    puts("00c1ea40_TEST PASS");
    return 0;
}
