#define FABLE_TEST_GROUP_DISTANCE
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

static int step, fail;
static EAXCONTEXTPROPERTIES value;
static int next(int n) { assert(++step==n); return fail==step ? -9 : 0; }
inline int CEAXListener::SetEAX4ContextPrimaryFXSlotID(GUID id) {
    assert(!memcmp(&id,&value.guidPrimaryFXSlotID,sizeof id)); return next(1);
}
#ifndef FABLE_TEST_GROUP_DISTANCE
inline int CEAXListener::SetEAX4ContextDistanceFactor(float f) {
    assert(f==value.flDistanceFactor); return next(2);
}
#endif
inline int CEAXListener::SetEAX4ContextAirAbsorptionHF(float f) {
#ifdef FABLE_TEST_GROUP_DISTANCE
    assert(m_Source.eax4Context.flDistanceFactor==value.flDistanceFactor);
    ++step;
#endif
    assert(f==value.flAirAbsorptionHF); return next(3);
}
inline int CEAXListener::SetEAX4ContextHFReference(float f) {
    assert(f==value.flHFReference); return next(4);
}
struct Fixture {
    static int run(CEAXListener& obj) {
        assert(&CEAXListener::SetEAX4ContextPrimaryFXSlotID && &CEAXListener::SetEAX4ContextDistanceFactor);
        assert(&CEAXListener::SetEAX4ContextAirAbsorptionHF && &CEAXListener::SetEAX4ContextHFReference);
        return obj.SetEAX4ContextAll(&value);
    }
    static long error(CEAXListener& obj) { return obj.m_lEAX4ErrorCode; }
};
int main() {
    const GUID* ids[]={&EAXPROPERTYID_EAX40_FXSlot0,&EAXPROPERTYID_EAX40_FXSlot1,
                       &EAXPROPERTYID_EAX40_FXSlot2,&EAXPROPERTYID_EAX40_FXSlot3,&EAX_NULL_GUID,&EAX_REVERB_EFFECT};
    const float air[]={-101,-100,-20,0,1}, hf[]={999,1000,8000,20000,20001};
    unsigned count=0;
    for(int i=0;i<6;++i) for(int j=0;j<5;++j) for(int k=0;k<5;++k)
    for(fail=0;fail<=4;++fail) {
        Storage<CEAXListener> image;
        CEAXListener& obj=image.reset();
        step=0;
        value.guidPrimaryFXSlotID=*ids[i];
        value.flDistanceFactor=fail==2 ? 0.0f : 3.5f;
        value.flAirAbsorptionHF=air[j]; value.flHFReference=hf[k];
        bool valid=i<5 && j>0 && j<4 && k>0 && k<4;
        int expect=valid ? (fail ? -9 : 0) : -3;
        int calls=valid ? (fail ? fail : 4) : 0;
#ifdef FABLE_TEST_GROUP_DISTANCE
        if(valid && fail==2) { expect=-3; calls=1; }
#endif
        assert(Fixture::run(obj)==expect && step==calls);
        assert(Fixture::error(obj)==(expect==-3 ? -2 : 0));
        ++count;
    }
    printf("%u cases\n",count);
    puts("00c67ae0_TEST PASS");
    return 0;
}
