#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_CINPUTMANAGER_EVENTSCANEND
#define FABLE_RETAIL_EVENT_SCAN_END_PASS33
#include "engine/CInputEventScanInfo.h"
#include "engine/CInputManager.h"
template<class T> union Memory {
    unsigned long align;
    unsigned char b[sizeof(T)];
    T* get() { return reinterpret_cast<T*>(b); }
};
int main()
{
    Memory<CInputManager> m;
    for(unsigned i=0;i<4096;++i){
        memset(m.b,i%256,sizeof(m.b));
        CInputEventScanInfo scan;
        scan.Started=(i%2)==1;
        scan.Index=i+9;
        long& running=*reinterpret_cast<long*>(m.b+0x20);
        running=i+1;
        unsigned char expected[sizeof(m.b)];
        memcpy(expected,m.b,sizeof(expected));
        long after=i;
        memcpy(expected+0x20,&after,4);
        m.get()->EventScanEnd(scan);
        if(scan.Started || scan.Index!=long(i+9) || memcmp(expected,m.b,sizeof(expected)))return 1;
    }
    std::printf("009f4ac0_TEST PASS 4096 varied input states\n");
    return 0;
}
