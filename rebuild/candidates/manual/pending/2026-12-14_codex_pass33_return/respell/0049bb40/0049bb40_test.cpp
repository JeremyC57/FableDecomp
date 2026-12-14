#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_CGAMEJOYSTICKMANAGER_MAINPLAYERJOYSTICK
#define FABLE_RETAIL_FRONTEND_JOYSTICK_PASS33
#include "engine/CGameJoystickManager.h"
template<class T> union Memory {
    unsigned long align;
    unsigned char b[sizeof(T)];
    T* get() { return reinterpret_cast<T*>(b); }
};
int main()
{
    Memory<CGameJoystickManager> m;
    for(unsigned i=0;i<4096;++i){
        memset(m.b,i%256,sizeof(m.b));
        m.get()->MainPlayerJoystickDeviceNumber=static_cast<long>(i)-2048;
        m.get()->MainPlayerJoystickDeviceNumberSet=(i%3)==1;
        if(m.get()->GetMainPlayerJoystickDeviceNumber()!=static_cast<long>(i)-2048)return 1;
    }
    std::printf("0049bb40_TEST PASS 4096 varied input states\n");
    return 0;
}
