#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define FABLE_RETAIL_CEAXLISTENER_PRIMARY_FX_SLOT
#define FABLE_RETAIL_CEAXBUFFER_CTOR_PASS23
struct Fixture;
#define private private: friend struct ::Fixture; private
#include "engine/CEAXBuffer.h"
#undef private
#include <float.h>
template<class T> union Storage {
    double alignment;
    unsigned char data[sizeof(T)];
    T& reset() { memset(data,0,sizeof data); return *reinterpret_cast<T*>(data); }
};
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot0 = {0xc4d79f1e, 0xf1ac, 0x436b, {0xa8, 0x1d, 0xa7, 0x38, 0xe7, 0x4, 0x54, 0x69}};
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot1 = {0x8c00e96, 0x74be, 0x4491, {0x93, 0xaa, 0xe8, 0xad, 0x35, 0xa4, 0x91, 0x17}};
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot2 = {0x1d433b88, 0xf0f6, 0x4637, {0x91, 0x9f, 0x60, 0xe7, 0xe0, 0x6b, 0x5e, 0xdd}};
extern "C" const GUID EAXPROPERTYID_EAX40_FXSlot3 = {0xefff08ea, 0xc7d8, 0x44ab, {0x93, 0xad, 0x6d, 0xbd, 0x5f, 0x91, 0x0, 0x64}};
extern "C" const GUID EAX_NULL_GUID = {0x0, 0x0, 0x0, {0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}};
extern "C" const GUID EAX_REVERB_EFFECT = {0xcf95c8f, 0xa3cc, 0x4849, {0xb0, 0xb6, 0x83, 0x2e, 0xcc, 0x18, 0x22, 0xdf}};

inline int CEAXListener::SetEAX4ContextPrimaryFXSlotID(GUID) { abort(); return -1; }
inline int CEAXListener::SetEAX4ContextAirAbsorptionHF(float) { abort(); return -1; }
inline int CEAXListener::SetEAX4ContextHFReference(float) { abort(); return -1; }
struct Fixture {
    static void require() {
        assert(&CEAXListener::SetEAX4ContextPrimaryFXSlotID && &CEAXListener::SetEAX4ContextAirAbsorptionHF && &CEAXListener::SetEAX4ContextHFReference);
    }
    static int set(CEAXListener& obj, float v) { return obj.SetEAX4ContextDistanceFactor(v); }
    static long error(CEAXListener& obj) { return obj.m_lEAX4ErrorCode; }
};
int main() {
    Fixture::require();
    const float values[]={-FLT_MAX,-101,-100,-40,-0.001f,0,FLT_MIN,0.1f,1,999,1000,7000,20000,20001,FLT_MAX};
    unsigned count=0;
    for(int i=0;i<15;++i) for(int k=0;k<15;++k)
    for(int slot=0;slot<=4;++slot) for(int effect=0;effect<4;++effect) {
        Storage<CEAXListener> first, second;
        CEAXListener& obj=first.reset();
        CEAXListener& expected=second.reset();
        obj.m_ListenerSlotID=slot==4 ? ~0ul : slot;
        if(slot!=4) {
            obj.m_Source.eax4FXSlot[slot].guidLoadEffect=(effect&1) ? EAX_REVERB_EFFECT : EAX_NULL_GUID;
            obj.m_Source.eax4FXSlot[slot].ulFlags=effect>>1;
        }
        obj.m_dwEAX3Changes=0x41;
        obj.m_Source.eax4Context.flDistanceFactor=values[i];
        memcpy(second.data,first.data,sizeof first.data);
        const float v=values[k];
        bool valid=v>=FLT_MIN && v<=FLT_MAX;
        if(!valid) expected.SetEAX4ErrorCode(-2);
        else if(i!=k) {
            expected.m_Source.eax4Context.flDistanceFactor=v;
            expected.m_dwEAX3Changes|=0x2000000;
        }
        assert(Fixture::set(obj,v)==(valid ? 0 : -3));
        assert(Fixture::error(obj)==(valid ? 0 : -2));
        assert(!memcmp(first.data,second.data,sizeof first.data));
        ++count;
    }
    printf("%u cases\n",count);
    puts("00c645d0_TEST PASS");
    return 0;
}
