#define FABLE_TEST_LINK_SUBJECT
#include "rebuild_abi.h"
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#include "engine/CBaseObjectPointer.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_ARGPASSER
#include "engine/NScreenEffect_CScreenEffectPriorityStack.h"
typedef NScreenEffect::CScreenEffectPriorityStack::CThingGraphicArgPasser Entry;

#include <stdio.h>
#include <string.h>
#include <assert.h>
static CBaseObjectPointer*& linkOf(void* self)
{
    return *reinterpret_cast<CBaseObjectPointer**>(static_cast<unsigned char*>(self)+4);
}
#ifndef FABLE_PASS33_REAL_POINTERS
inline CBaseIntelligentPointer::CBaseIntelligentPointer() { linkOf(this)=0; }
inline CBaseIntelligentPointer::~CBaseIntelligentPointer() {
    if (linkOf(this)) --linkOf(this)->refcount;
}
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    CBaseObjectPointer*& link=linkOf(const_cast<CBaseIntelligentPointer*>(this));
    if (link && !link->object) { --link->refcount; link=0; }
    return link ? link->object : 0;
}
inline void CBaseIntelligentPointer::SetPItem(CBaseObject* item) {
    if (item) { linkOf(this)=linkOf(item); ++linkOf(this)->refcount; }
}
#endif

int main()
{
#ifndef FABLE_PASS33_REAL_POINTERS
    { CBaseIntelligentPointer empty; empty.SetPItem(empty.GetPItem()); }
#endif
    const unsigned offset=0;
    assert(sizeof(Entry)==9);
    for (unsigned i=0;i!=4096;++i) {
        unsigned count=i%9;
        unsigned input[32]={0}, output[32], objects[8][2]={0};
        CBaseObjectPointer refs[8];
        memset(output,0x5a,sizeof(output));
        Entry* src=reinterpret_cast<Entry*>(input);
        Entry* dst=reinterpret_cast<Entry*>(output);
        unsigned k;
        for(k=0;k<8;++k) {
            unsigned char* bytes=reinterpret_cast<unsigned char*>(src+k);
            unsigned kind=(i+k*3)%5;
            refs[k].object=kind>1 ? reinterpret_cast<CBaseObject*>(objects[k]) : 0;
            refs[k].refcount=5+k;
            linkOf(objects[k])=&refs[k];
            linkOf(bytes+offset)=kind ? &refs[k] : 0;
            bytes[8]=static_cast<unsigned char>((i+k)&1);
        }
        Entry* end=std::__uninitialized_copy(src, src + count, dst, std::__false_type());
        assert(end==dst+count);
        for(k=0;k<count;++k) {
            unsigned index=k;
            unsigned char* at=reinterpret_cast<unsigned char*>(dst+k);
            assert(linkOf(at+offset)==(refs[index].object ? refs+index : 0));
            assert(*reinterpret_cast<void**>(at+offset)!=0);
            assert(at[8]==((i+index)&1));
        }
        for(k=0;k<8;++k) {
            unsigned uses=k<count ? 1 : 0;
            unsigned kind=(i+k*3)%5;
            assert(refs[k].refcount==5+k+(kind>1 ? uses : 0)-(kind==1 && uses ? 1 : 0));
        }
        for(k=count*sizeof(Entry);k<sizeof(output);++k)
            assert(reinterpret_cast<unsigned char*>(output)[k]==0x5a);
    }
    printf("006a3130_TEST PASS 4096 ranges including empty and expired handles\n");
    return 0;
}
