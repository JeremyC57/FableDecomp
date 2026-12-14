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
struct Fixture {
    static int commit(CEAXListener& obj) { return obj.CommitEAX3(); }
};
static unsigned pending, buffered;
static CEAXBuffer* order[3];
inline int CEAXBuffer::CommitEAX3() {
    assert(buffered<3 && order[buffered++]==this);
    assert(m_dwEAX3Changes==0x400040);
    return -7;
}
inline void CEAXListener::AddToChangesList(IDENTIFIER id, unsigned long prop, void* data, long extra) {
    assert(!extra);
    if(pending & 0x2000000) {
        assert(id==LISTENERUPDATE && prop==4 && data==&m_Dest.flDistanceFactor);
        assert(m_Dest.flDistanceFactor==7.5f);
        pending^=0x2000000;
        return;
    }
    assert(id==EAX3LISTENER);
    if(pending & 0x1000000) {
        assert(prop==EAXREVERB_ALLPARAMETERS && data==&m_Dest.eax3LP);
        pending&=~0x1ffffff;
        return;
    }
    void* members[]={
        &m_Dest.eax3LP.ulEnvironment,
        &m_Dest.eax3LP.flEnvironmentSize,
        &m_Dest.eax3LP.flEnvironmentDiffusion,
        &m_Dest.eax3LP.lRoom,
        &m_Dest.eax3LP.lRoomHF,
        &m_Dest.eax3LP.lRoomLF,
        &m_Dest.eax3LP.flDecayTime,
        &m_Dest.eax3LP.flDecayHFRatio,
        &m_Dest.eax3LP.flDecayLFRatio,
        &m_Dest.eax3LP.lReflections,
        &m_Dest.eax3LP.flReflectionsDelay,
        &m_Dest.eax3LP.vReflectionsPan,
        &m_Dest.eax3LP.lReverb,
        &m_Dest.eax3LP.flReverbDelay,
        &m_Dest.eax3LP.vReverbPan,
        &m_Dest.eax3LP.flEchoTime,
        &m_Dest.eax3LP.flEchoDepth,
        &m_Dest.eax3LP.flModulationTime,
        &m_Dest.eax3LP.flModulationDepth,
        &m_Dest.eax3LP.flAirAbsorptionHF,
        &m_Dest.eax3LP.flHFReference,
        &m_Dest.eax3LP.flLFReference,
        &m_Dest.eax3LP.flRoomRolloffFactor,
        &m_Dest.eax3LP.ulFlags,
    };
    unsigned first=0;
    while(first<24 && !(pending&(1u<<first))) ++first;
    assert(first<24 && first+2==prop && members[first]==data);
    pending^=1u<<first;
}
int main() {
    assert(&CEAXListener::AddToChangesList && &CEAXBuffer::CommitEAX3);
    unsigned count=0;
    for(unsigned mask=0;mask<256;++mask) for(unsigned bits=0;bits<16;++bits)
    for(unsigned n=0;n<=3;++n) {
        Storage<CEAXListener> image;
        Storage<CEAXBuffer> buffers[3];
        Storage<CEAXBufferList> links[3];
        CEAXListener& obj=image.reset();
        for(unsigned i=n;i>0;--i) {
            CEAXBufferList& link=links[i-1].reset();
            link.lpNext=obj.m_lpBufferList;
            obj.m_lpBufferList=&link;
            order[i-1]=link.lpEAXBuffer=&buffers[i-1].reset();
            link.lpEAXBuffer->m_dwEAX3Changes=0x40;
        }
        obj.m_Listener.flDistanceFactor=2.5f;
        obj.m_Source.eax4Context.flDistanceFactor=3;
        buffered=0;
        unsigned start=mask*0x10101u | (bits<<24);
        pending=start&0x3ffffff;
        obj.m_dwEAX3Changes=start;
        assert(Fixture::commit(obj)==0);
        assert(obj.m_dwEAX3Changes==(start&0x8000000));
        assert(!pending && buffered==((bits&4) ? n : 0));
        assert(obj.m_Dest.flDistanceFactor==((bits&2) ? 7.5f : 0));
        ++count;
    }
    printf("%u cases\n",count);
    puts("00c67f60_TEST PASS");
    return 0;
}
