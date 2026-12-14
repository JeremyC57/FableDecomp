#define FABLE_TEST_LINK_SUBJECT
#include "engine/CBaseObjectPointer.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThingCreatureBase;
typedef CIntelligentPointer<CThingCreatureBase> Handle;

static CBaseObjectPointer*& record(void* p)
{
    return *reinterpret_cast<CBaseObjectPointer**>(static_cast<unsigned char*>(p)+4);
}
#ifndef FABLE_PASS33_TRIGGERER_OWNERS
inline CBaseIntelligentPointer::CBaseIntelligentPointer() { record(this)=0; }
inline CBaseIntelligentPointer::~CBaseIntelligentPointer() {
    if (record(this)) --record(this)->refcount;
}
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    CBaseObjectPointer* p=record(const_cast<CBaseIntelligentPointer*>(this));
    return p ? p->object : 0;
}
inline void CBaseIntelligentPointer::SetPItem(CBaseObject* p) {
    if (record(this)) --record(this)->refcount;
    record(this)=p ? record(p) : 0;
    if (p) ++record(this)->refcount;
}
#endif

int main()
{
#ifndef FABLE_PASS33_TRIGGERER_OWNERS
    { CBaseIntelligentPointer item; item.SetPItem(item.GetPItem()); }
#endif
    for(unsigned trial=0;trial!=4096;++trial) {
        unsigned actors[4][2]={0}, generator[64]={0}, memory[40]={0}, key[2]={0};
        CBaseObjectPointer refs[4];
        for(unsigned j=0;j<4;++j) {
            refs[j].object=reinterpret_cast<CBaseObject*>(actors[j]);
            refs[j].refcount=32;
            record(actors[j])=refs+j;
        }
        const unsigned count=trial%17;
        const unsigned needle=(trial/17)%4;
        Handle* first=reinterpret_cast<Handle*>(memory);
        Handle* last=first+count;
        Handle& value=*reinterpret_cast<Handle*>(key);
        record(key)=refs+needle;
        unsigned pos=0,hit=count;
        CBaseObjectPointer* expected[18];
        for(unsigned k=0;k<count;++k) {
            unsigned ix=((trial>>4)+k*(trial%5)+(k>>2))%5;
            CBaseObjectPointer* input=ix<4 ? refs+ix : 0;
            new(first+k) Handle;
            record(first+k)=input;
            if (input==record(key)) {
                if (hit==count) hit=k;
            } else expected[pos++]=input;
        }

        unsigned lo=trial%(count+1),hi=lo+((trial>>3)%(count-lo+1));
        pos=0;
        for(unsigned k2=0;k2<count;++k2)
            if(k2<lo || k2>=hi) expected[pos++]=record(first+k2);
        Handle** range=reinterpret_cast<Handle**>(generator);
        range[0]=first; range[1]=last; range[2]=first+17;
        std::vector<Handle>* vec=reinterpret_cast<std::vector<Handle>*>(generator);
        assert(vec->erase(first+lo,first+hi)==first+lo);
        assert(range[0]==first && range[1]==first+pos && range[2]==first+17);
        for(unsigned i=0;i<pos;++i)assert(record(first+i)==expected[i]);
    }
    printf("0074d3e0_TEST PASS 4096 creature pointer ranges\n");
    return 0;
}
