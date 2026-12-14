#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_CINPUTEVENT_ACCESSORS
#include "engine/CInputEvent.h"
template<class T> union Memory {
    unsigned long align;
    unsigned char b[sizeof(T)];
    T* get() { return reinterpret_cast<T*>(b); }
};
int main()
{
    Memory<CInputEvent> m;
    for(unsigned i=0;i<4096;++i){
        memset(m.b,i%256,sizeof(m.b));
        long number=static_cast<long>(i*1047547u);
        m.get()->DeviceNumber=number;
        if(m.get()->GetDeviceNumber()!=number)return 1;
    }
    std::printf("00a03b60_TEST PASS 4096 varied input states\n");
    return 0;
}
