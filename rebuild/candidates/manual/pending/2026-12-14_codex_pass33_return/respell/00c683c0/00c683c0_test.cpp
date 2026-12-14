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
static int called, cleared, committed, response, commitResult;
static _CHANGES marker;
static void* input;
inline void CEAXListener::DeleteChangesList() { ++cleared; lpChanges=0; }
inline int CEAXListener::CommitEAX3() { ++committed; lpChanges=&marker; return commitResult; }
inline int CEAXListener::SetEAX4ContextAll(EAXCONTEXTPROPERTIES* p) {
    assert(p==input); called=1; return response;
}
inline int CEAXListener::SetEAX4ContextPrimaryFXSlotID(GUID id) {
    assert(!memcmp(input,&id,sizeof id)); called=2; return response;
}
inline int CEAXListener::SetEAX4ContextDistanceFactor(float f) {
    assert(f==*(float*)input); called=3; return response;
}
inline int CEAXListener::SetEAX4ContextAirAbsorptionHF(float f) {
    assert(f==*(float*)input); called=4; return response;
}
inline int CEAXListener::SetEAX4ContextHFReference(float f) {
    assert(f==*(float*)input); called=5; return response;
}
struct Fixture {
    static long error(CEAXListener& obj) { return obj.m_lEAX4ErrorCode; }
    static void bind() {
        assert(&CEAXListener::SetEAX4ContextAll && &CEAXListener::SetEAX4ContextPrimaryFXSlotID);
        assert(&CEAXListener::SetEAX4ContextDistanceFactor && &CEAXListener::SetEAX4ContextAirAbsorptionHF);
        assert(&CEAXListener::SetEAX4ContextHFReference && &CEAXListener::CommitEAX3);
        assert(&CEAXListener::DeleteChangesList);
    }
};
int main() {
    Fixture::bind();
    unsigned count=0;
    const unsigned sizes[]={0,28,16,4,4,4,4,0,0};
    EAXCONTEXTPROPERTIES ctx;
    memset(&ctx,0x3f,sizeof ctx);
    for(int id=0;id<=8;++id) for(unsigned len=0;len<=32;++len)
    for(int key=0;key<16;++key) {
        Storage<CEAXListener> image;
        CEAXListener& obj=image.reset();
        _CHANGES original;
        _CHANGES* out=&original;
        obj.lpChanges=&original;
        cleared=called=committed=0;
        input=(key&1) ? &ctx : 0;
        response=(key&2) ? -4 : 9;
        commitResult=(key&4) ? -5 : 8;
        bool deferred=(key&8)!=0;
        bool ok=!!input && len>=sizes[id];
        int step=id>0 && id<6 && ok ? id : 0;
        int value=step ? response : id ? -3 : 0;
        bool commit=value>=0 && !deferred;
        int result=obj.EAX4Context(id|(deferred ? 0x80000000ul : 0),input,len,&out);
        assert(cleared==1 && called==step && committed==int(commit));
        assert(result==(commit ? commitResult : value));
        assert(out==(commit && commitResult>=0 ? &marker : &original));
        assert(Fixture::error(obj)==(id==6 && ok ? -1 : 0));
        ++count;
    }
    printf("%u cases\n",count);
    puts("00c683c0_TEST PASS");
    return 0;
}
