#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#include "libpk/CSampleRef.h"
#include <assert.h>
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
template<class T> void keep(T p) { if (!p) abort(); }
int main()
{
    unsigned long image[sizeof(CSampleRef)/4],sample[8];
    CSampleRef* ref=reinterpret_cast<CSampleRef*>(image);
    for (unsigned i=0;i<4096;++i) {
        memset(image,i,sizeof(image));
        CSample* chosen=(i&1) ? reinterpret_cast<CSample*>(sample) : 0;
        ref->Sample=reinterpret_cast<CSoundSample*>(chosen);
        unsigned long before[4];
        memcpy(before,image,sizeof(before));
        assert(ref->GetSample()==chosen && !memcmp(before,image,sizeof(image)));
    }
    puts("00c25c60_TEST PASS");
    return 0;
}
