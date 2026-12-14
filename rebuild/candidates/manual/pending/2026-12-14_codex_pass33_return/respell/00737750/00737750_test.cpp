#define FABLE_TEST_LINK_SUBJECT
#include "engine/CBaseObjectPointer.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_SHOP_POINTER_COPY_LOCAL
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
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



int main()
{
    for (unsigned trial=0; trial<8192; ++trial) {
        unsigned actors[12][2]={0}, block[64]={0};
        CBaseObjectPointer refs[12];
        for(unsigned j=0;j<12;++j) {
            refs[j].object=reinterpret_cast<CBaseObject*>(actors[j]);
            refs[j].refcount=0;
            record(actors[j])=refs+j;
        }
        {
            const unsigned count=trial%11;
            const unsigned target=(trial/11)%12;
            unsigned capacity=count+((trial/132)%2);
            Handle* first=static_cast<Handle*>(malloc(sizeof(Handle)*(capacity+1)));
            assert(first);
            for(unsigned i=0;i<count;++i) {
                new(first+i) Handle;
                first[i].SetPItem(refs[i].object);
            }
            Handle key;
            key.SetPItem(refs[target].object);
            unsigned memory[24]={0};
            Handle* out=reinterpret_cast<Handle*>(memory);
            Handle* end=std::__uninitialized_copy(first,first+count,out,std::__false_type());
            assert(end==out+count);
            for(unsigned j=0;j<count;++j) {
                assert(out[j].GetPItem()==refs[j].object);
                out[j].~Handle();
            }
            for(unsigned k=0;k<count;++k) first[k].~Handle();
            free(first);
        }
        for(unsigned z=0;z<12;++z) assert(refs[z].refcount==0);
    }
    printf("00737750_TEST PASS 8192 pointer sequence cases\n");
    return 0;
}
