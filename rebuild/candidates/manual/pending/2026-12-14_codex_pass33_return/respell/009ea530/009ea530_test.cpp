#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_FRONTEND_INPUT_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "engine/CConsole.h"
template<class T> union Memory {
    unsigned long align;
    unsigned char b[sizeof(T)];
    T* get() { return reinterpret_cast<T*>(b); }
};
int main()
{
    Memory<CConsole> m;
    for(unsigned i=0;i<4096;++i){
        memset(m.b,i%256,sizeof(m.b));
        Memory<CInputEvent> event;
        memset(event.b,255-(i%256),sizeof(event.b));
        unsigned char saved[sizeof(m.b)];
        memcpy(saved,m.b,sizeof(m.b));
        if(m.get()->ProcessInput(*event.get()) || memcmp(saved,m.b,sizeof(m.b)))return 1;
    }
    std::printf("009ea530_TEST PASS 4096 varied input states\n");
    return 0;
}
