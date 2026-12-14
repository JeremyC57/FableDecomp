#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#include "engine/CInputTypeMouseButtonEvent.h"
int main(){
    unsigned cases=0;
    for(int present=-16;present<48;++present)for(int requested=-32;requested<96;++requested){
        union{long align;unsigned char bytes[sizeof(CInputTypeMouseButtonEvent)];} storage;
        memset(storage.bytes,0x39,sizeof(storage));memcpy(storage.bytes+4,&present,4);unsigned char before[sizeof(storage)];memcpy(before,storage.bytes,sizeof(storage));
        CInputTypeMouseButtonEvent* item=reinterpret_cast<CInputTypeMouseButtonEvent*>(storage.bytes);
        if(item->CInputTypeMouseButtonEvent::IsInputTypeWithMouseButton(static_cast<EMouseButtonControl>(requested))!=(present==requested) || memcmp(before,storage.bytes,sizeof(storage)))return 1;
        ++cases;
    }printf("00447a90_TEST PASS %u controller comparisons\n",cases);return 0;
}
