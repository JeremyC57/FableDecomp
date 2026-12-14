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
class CThing;
typedef CIntelligentPointer<const CThing> Handle;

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

namespace std {
template<> Handle* __fastcall __copy(Handle*,Handle*,Handle*,const random_access_iterator_tag&,int*);
}

int main()
{
    for(unsigned trial=0; trial<8192; ++trial) {
        unsigned actors[5][2]={0}, storage[32]={0};
        CBaseObjectPointer refs[5];
        for(unsigned j=0;j<5;++j) {
            refs[j].object=reinterpret_cast<CBaseObject*>(actors[j]);
            refs[j].refcount=0;
            record(actors[j])=refs+j;
        }
        const unsigned count=trial%17;
        const unsigned lo=(trial/17)%(count+1);
        const unsigned hi=lo+(trial/31)%(count-lo+1);
        Handle* first=reinterpret_cast<Handle*>(storage);
        CBaseObjectPointer* original[16];
        for(unsigned i=0;i<count;++i) {
            unsigned pick=(trial+i*i+(trial>>4))%7;
            original[i]=pick<5 ? refs+pick : 0;
            new(first+i) Handle;
            first[i].SetPItem(original[i] ? original[i]->object : 0);
        }
        const unsigned removed=hi-lo;
        const unsigned remaining=count-removed;
        Handle* end=std::__copy(first+hi, first+count, first+lo,
                                std::random_access_iterator_tag(), (int*)0);
        assert(end==first+remaining);
        const unsigned alive=count;
        unsigned expected[5]={0};
        for(unsigned k=0;k<alive;++k) {
            unsigned ix=(k<lo || k>=remaining) ? k : k+removed;
            assert(record(first+k)==original[ix]);
            assert(first[k].GetPItem()==(original[ix] ? original[ix]->object : 0));
            if(original[ix]) ++expected[original[ix]-refs];
        }
        for(unsigned r=0;r<5;++r) assert(refs[r].refcount==expected[r]);
        for(unsigned a=0;a<alive;++a) first[a].~Handle();
        for(unsigned z=0;z<5;++z) assert(refs[z].refcount==0);
    }
    printf("00737d50_TEST PASS 8192 range and ownership cases\n");
    return 0;
}
