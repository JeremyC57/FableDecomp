#define FABLE_RETAIL_CRAMPEDPARAM_GETVALUE
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#include "engine/CAmbientCube.h"


#include <assert.h>
#include <stdio.h>
#include <new>
#include <stdlib.h>
#include <string.h>
template<class T> union Storage {
    double align;
    unsigned char bytes[sizeof(T)];
    T* reset() { memset(bytes,0,sizeof(bytes)); return reinterpret_cast<T*>(bytes); }
};

int main() {
    Storage<CAmbientCube> store;
    CAmbientCube* cube=store.reset();
    for(unsigned n=0;n<65536;++n) {
        float value=(int(n)-32768)*.00025f;
        if ((n%11)==0) value=(n&2) ? kPi : kMinusPi;
        cube->m_level.m_value=value;
        cube->m_level.m_bAngle=(n&1)!=0;
        float expected=value;
        if (cube->m_level.m_bAngle) {
            if (value>=kPi) expected=value-kTwoPi;
            if (value<kMinusPi) expected=value+kTwoPi;
        }
        float actual=cube->GetLevel();
        assert(expected==actual && cube->m_level.m_value==value);
    }
    puts("00c45940_TEST PASS");
    return 0;
}
