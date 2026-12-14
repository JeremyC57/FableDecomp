#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#include "engine/CIntelligentPointer.h"
#include <cassert>
#include <cstdio>
#include <new>
class CThing;
static unsigned setCalls, startCalls, endCalls;
template<class T> static T& at(void* p,unsigned offs) {return *reinterpret_cast<T*>(static_cast<char*>(p)+offs);}
inline CBaseIntelligentPointer::CBaseIntelligentPointer() {at<void*>(this,4)=0;++startCalls;}
inline CBaseIntelligentPointer::~CBaseIntelligentPointer() {++endCalls;}
inline void CBaseIntelligentPointer::SetPItem(CBaseObject* obj) {at<CBaseObject*>(this,4)=obj;++setCalls;}
int main() {
    unsigned cases=0;
    {CBaseIntelligentPointer base;base.SetPItem(0);}
    startCalls=endCalls=setCalls=0;
    for(unsigned i=0;i<4096;++i) {
        unsigned long actors[24]={0},storage[2]={0xa5a5a5a5,0xa5a5a5a5};
        CThing* actor=i%7?reinterpret_cast<CThing*>(actors+i%24):0;
        CIntelligentPointer<CThing>* ptr=new(storage) CIntelligentPointer<CThing>(actor);
        assert(at<CThing*>(ptr,4)==actor && storage[0]!=0xa5a5a5a5);
        ptr->~CIntelligentPointer<CThing>();
        assert(++cases==setCalls && cases==startCalls && cases==endCalls);
    }
    printf("004a96f0_TEST PASS %u null and stored object constructions\n",cases);
    return 0;
}
